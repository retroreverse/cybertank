"""Emit the C translation units for the byte-exact INFCT.DLL link.

Layout facts recovered from the archived DLL (all offsets are DATA-relative):

  0x0000-0x00c7  C0D32.OBJ startup data (genuine Borland object)
  0x00c8-0x0137  terrain table, owned by the first module object (U2.C)
  0x0138-0x29a7  remaining initialized module data (XDATA.C)
  0x29a8-0x2b1b  CW32MTI.LIB exception data (XXV)
  0x2b1c-0x34e3  registration library module data (REG.C in REG.LIB)
  0x34e4-        BSS: module (XDATA.C, SEG3.C, XBSS.C), runtime, REG.C

TLINK32 gives a zero-length contribution that follows an unaligned end a
four-byte slot, so every object here either carries bytes in a segment or
follows an aligned end in that segment. Initialized data is written as typed
C (typed_data.py): text as string literals, objects the sources declare with
their declared types, pointer cells with the names of their targets, tables
as structure arrays, the registration lookup matrices as ten rows of ten
characters.
This tool writes the text into the sources; it prints none of it.
"""
from collections import defaultdict
from pathlib import Path
import json
import os
import re

import pefile

import symbol_names
import typed_data
from humanize_sources import humanize
from symbol_names import name_globals

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
TARGET = Path(os.environ.get('INFCT_NT_DLL',
    str(Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'rmbbs/oracle/byo-modules/cybertank/nt/INFCTW3N/payload/INFCT.DLL')))
BASE = 0x40f000
HEAD_START, HEAD_END = 0xc8, 0x138
DATA_END = 0x29a8
REG_ROWS, REG_STRINGS, REG_END = 0x2b1c, 0x338c, 0x34e4

pe = pefile.PE(str(TARGET))
data = next(s.get_data() for s in pe.sections if s.Name.rstrip(b'\0') == b'DATA')
relocated = {
    entry.rva - 0xf000
    for block in pe.DIRECTORY_ENTRY_BASERELOC
    for entry in block.entries
    if entry.type == 3 and 0xf000 <= entry.rva < 0x13000
}
symbols = json.loads((ROOT / 'analysis/symbol-map.json').read_text())['parts']


def collect(first, last):
    found = defaultdict(list)
    for part in symbols.values():
        for name, va in part.items():
            if ':' not in name and isinstance(va, int) and first <= va < last:
                if name not in found[va]:
                    found[va].append(name)
    return found


def literal_addresses():
    """Locate SEG7.C's string literals in the module data."""
    source = (HERE / 'SEG7.C').read_text()
    result = {}
    previous = 0
    for match in re.finditer(r'(?<![\w#])"((?:[^"\\\n]|\\.)*)"', source):
        line = source[source.rfind('\n', 0, match.start()) + 1:match.start()]
        if line.lstrip().startswith('#'):
            continue
        text = match.group(1)
        assert '\\' not in text, text
        blob = b'\0' + text.encode() + b'\0'
        hits = []
        cursor = data.find(blob, 0, DATA_END)
        while cursor >= 0:
            hits.append(cursor + 1)
            cursor = data.find(blob, cursor + 1, DATA_END)
        # The compiler pooled these literals in source order.
        hits = [hit for hit in hits if hit > previous]
        assert hits, len(text)
        previous = result[text] = hits[0]
    return result


def source_types():
    """Types the recovered sources declare, by name."""
    db = typed_data.TypeDB(int_size=4, default_pack=1)
    for name in ('common.h', 'nt.h', 'nt_report.c', 'calibration.c',
                 *('part%02d.c' % n for n in range(1, 8))):
        db.read(symbol_names.name_members(name, (ROOT / 'src' / name).read_text()))
    tables = typed_data.TypeDB(int_size=4, default_pack=1)
    tables.read(symbol_names.DATA_TABLES)
    for name, kinds in tables.decls.items():
        db.decls[name] = kinds
    return db, set(tables.decls)


def code_target(pointer, functions):
    """A relocated cell that points into CODE: the function, or an offset."""
    name = functions.get(pointer)
    if name:
        return typed_data.Target('code', name, 'extern void %s();' % name)
    return typed_data.Target(
        'code', '(void (*)())((char *)sub_02_0000 + %d)' % (pointer - 0x40115c),
        'extern void sub_02_0000(void);')


def bss(unit, hints, first, last):
    names = collect(first, last)
    points = sorted(names)
    cursor = first
    for i, va in enumerate(points):
        if cursor < va:
            unit.add_bss(f'gap_{cursor:x}', cursor, va)
        stop = points[i + 1] if i + 1 < len(points) else last
        unit.add_bss(names[va][0][1:], va, stop, hints(names[va]))
        cursor = stop


def main():
    assert len(data) == 0x3600
    literals = literal_addresses()
    addresses = collect(BASE, BASE + DATA_END)
    for name, va in {'nt_sender': 0x40f631, 'nt_recipient': 0x40f637,
                     'nt_body': 0x40f64c, 'nt_subject': 0x40f662}.items():
        addresses[va].insert(0, '_' + name)
    addresses[0x40f178].remove('_ct_midnight_log_file')
    addresses[0x40f178].insert(0, '_ct_midnight_log_file')
    literal_names = {}
    for text, offset in literals.items():
        va = BASE + offset
        if not addresses[va]:
            addresses[va].append(f'_nt_text_{va:x}')
        literal_names[text] = addresses[va][0][1:]
    ordered = sorted(addresses)
    assert ordered[0] == BASE + HEAD_START and BASE + HEAD_END in addresses
    assert not any(HEAD_START < va - BASE < HEAD_END for va in ordered)
    assert not any(data[0x29a5:DATA_END])

    db, whole_tables = source_types()

    def hints(names):
        found = []
        # a table declared whole wins over the shards' views of it
        names = [n for n in names if n[1:] in whole_tables] or names
        for name in names:
            for kind in db.decls.get(name[1:], ()):
                if kind not in found:
                    found.append(kind)
        return typed_data.order_hints(found)

    functions = {}
    for part in symbols.values():
        for name, va in part.items():
            if isinstance(va, int) and re.fullmatch(r'_sub_\d\d_[0-9a-f]{4}', name):
                functions[va] = name[1:]
    relocations = {}
    for offset in relocated:
        pointer = int.from_bytes(data[offset:offset + 4], 'little')
        if 0x401000 <= pointer < 0x40f000:
            relocations[BASE + offset] = code_target(pointer, functions)
        else:
            assert 0x40f000 <= pointer < 0x413000, (hex(offset), hex(pointer))
            relocations[BASE + offset] = typed_data.Target('data', pointer)
    first_name = addresses[BASE + HEAD_END][0][1:]

    text_names, taken = {}, set()

    def autoname(va):
        if BASE + REG_STRINGS <= va < BASE + REG_END:
            return f'ct_code_text_{va - BASE - REG_STRINGS:03x}'
        if va not in text_names:
            start = va - BASE
            text = data[start:data.index(b'\0', start)] if start < DATA_END else b''
            text_names[va] = symbol_names.text_name(text, taken) or f'nt_data_{va:x}'
        return text_names[va]

    def outside(va):
        # storage no unit here defines: an offset from the first module object
        return f'(char *)&{first_name} + {va - BASE - HEAD_END}', True, None

    program = typed_data.Program(lambda a, b: data[a - BASE:b - BASE], relocations,
                                 autoname, outside)

    # First module object: SEG2 code plus the terrain table at DATA+0xc8.
    head_name = addresses[BASE + HEAD_START][0][1:]
    assert head_name == 'ct_terrain'
    assert all(BASE + 0x195 <= int.from_bytes(data[o:o + 4], 'little') < BASE + 0x19f + 0x60
               for o in relocated if HEAD_START <= o < HEAD_END)
    # SEG2.C has read the shared headers: the types it defines are in scope,
    # and the text it declares needs no second declaration.
    scope = typed_data.TypeDB(int_size=4, default_pack=1)
    for name in ('common.h', 'nt.h'):
        scope.read((ROOT / 'src' / name).read_text())
    scope.read((HERE / 'SEG2.C').read_text())
    head = typed_data.Unit(program, known_types=set(scope.typedefs) |
                           {'struct ' + tag for tag in scope.structs})
    head.add(head_name, BASE + HEAD_START, BASE + HEAD_END,
             hints(addresses[BASE + HEAD_START]))

    # Remaining initialized module data and the leading module BSS.
    module = typed_data.Unit(program)
    for i, va in enumerate(ordered[1:], 1):
        stop = ordered[i + 1] if i + 1 < len(ordered) else BASE + DATA_END
        module.add(addresses[va][0][1:], va, stop, hints(addresses[va]))
    bss(module, hints, 0x4124e4, 0x412b28)
    trailing = typed_data.Unit(program)
    bss(trailing, hints, 0x412b38, 0x412d46)

    # Registration library module: the lookup table and its text.
    text_unit = typed_data.Unit(program)
    text_unit.add('ct_code_strings', BASE + REG_STRINGS, BASE + REG_END, char=True)
    rows = []
    for row in range(20):
        offset = REG_ROWS + 108 * row
        assert {offset, offset + 4} <= relocated
        targets = [int.from_bytes(data[offset + j:offset + j + 4], 'little') for j in (0, 4)]
        assert all(BASE + REG_STRINGS <= target < BASE + REG_END for target in targets)
        cells = []
        for target in targets:
            expression, is_char = text_unit.address(target)
            cells.append(expression if is_char else '(char *)' + expression)
        # ten rows of ten letters and digits, without terminators
        matrix = data[offset + 8:offset + 108].decode('ascii')
        assert matrix.isalnum()
        lines_of_ten = ['"%s"' % matrix[i:i + 10] for i in range(0, 100, 10)]
        rows.append('    {%s, %s,\n     {%s,\n      %s}},' % (
            cells[0], cells[1], ', '.join(lines_of_ten[:5]), ', '.join(lines_of_ten[5:])))
    reg_text = text_unit.render()

    head_text = head.render()
    declared = set(scope.decls)
    head_text = '\n'.join(line for line in head_text.split('\n')
                          if not (line.startswith('extern ') and
                                  re.search(r'(\w+)(?:\[\])?;$', line).group(1) in declared))
    (HERE / 'U2.C').write_text(humanize(
        '/* First module object: its code and the terrain table. */\n'
        '#define ct_terrain ct_terrain_record_view\n'
        '#include "SEG2.C"\n'
        '#undef ct_terrain\n' + name_globals(head_text)))
    first_bss = next(a for a in module.atoms if a.category.startswith('bss'))
    marker = '\n' + first_bss.define(module) + '\n'
    text = module.render(
        ['/* Target-derived initialized module data, emitted by Borland C. */',
         'extern void sub_02_0000(void);'])
    assert text.count(marker) == 1
    (HERE / 'XDATA.C').write_text(humanize(symbol_names.name_storage(symbol_names.name_module(
        name_globals(text.replace(
            marker, '\n/* Recovered uninitialized module data. */' + marker))))))
    (HERE / 'XBSS.C').write_text(humanize(symbol_names.name_storage(name_globals(
        trailing.render(['/* Recovered uninitialized module data. */'])))))

    # Last module object: literals name their recovered storage.
    source = (HERE / 'SEG7.C').read_text()
    externs = ''.join(f'extern unsigned char {name}[];\n'
                      for name in sorted(set(literal_names.values()))
                      if not re.search(r'\b' + name + r'\b', source))
    for text_value, name in literal_names.items():
        source, count = re.subn(r'(?<![\w#])"' + re.escape(text_value) + '"',
                                '(char *)' + name, source)
        assert count == 1, count
    (HERE / 'U7.C').write_text('/* SEG7.C with literal storage named. */\n' +
                               externs + source)

    # Registration library module: table, strings, then code.
    lines = ['/* Recovered NT registration lookup and key comparison. */',
             '#include <string.h>',
             'typedef struct CtCodeRow {',
             '    char *module;',
             '    char *description;',
             '    char matrix[10][10];',
             '} CtCodeRow;']
    lines += text_unit.externs
    lines += ['CtCodeRow ct_code_rows[20] = {'] + rows + ['};', reg_text.rstrip('\n')]
    body = (HERE / 'VALIDATE.C').read_text()
    start = body.index('extern __declspec(dllimport) char bturno[];')
    body = body[start:]
    old = 'char ct_derived_key[9];\nCtCodeRow *ct_found_row;\n'
    assert old in body
    body = body.replace(old,
                        'char ct_derived_key[9];\n'
                        'CtCodeRow ct_code_row;\n'
                        'CtCodeRow *ct_found_row;\n')
    (HERE / 'REG.C').write_text(humanize('\n'.join(lines) + '\n' + body))
    print('data objects', len(ordered), 'literals', len(literal_names),
          'relocated cells', len(relocated))
    (HERE / 'DATA-TYPES.LOG').write_text(
        '\n'.join(note for u in (head, module, trailing, text_unit) for note in u.notes) + '\n')
    print('written as:', typed_data.summary(program),
          '; registration matrices: 20 x 10 rows of text')


if __name__ == '__main__':
    main()
