"""Presentation changes only: names, function notes and NT member offsets.

Do not normalize expressions, declarations, packing or compiler pragmas here.
The Borland compiler's choices for those spellings are part of the build.
"""
import os
from pathlib import Path
import json
import re

import typed_data

HERE = Path(__file__).resolve().parent
LEXEMES = re.compile(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|'
                     r'/\*.*?\*/|//[^\n]*|\b[A-Za-z_]\w*\b', re.S)


def rename_identifiers(source, names):
    """Leave text and character literals alone, including private table text."""
    def replace(match):
        token = match.group()
        if token.startswith(('"', "'")):
            return token
        if token.startswith(('/*', '//')):
            return re.sub(r'\b[A-Za-z_]\w*\b',
                          lambda m: names.get(m.group(), m.group()), token)
        if token.startswith('CT_BUILD_'):
            return 'CT_BUILD_' + names.get(token[9:], token[9:])
        return names.get(token, token)
    return LEXEMES.sub(replace, source)


def function_notes(source, names):
    """Keep the recovered descriptions, and cite the NT address of every body."""
    functions = json.loads((Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'analysis/correspondence.json').read_text())['functions']
    addresses = {f['dos_symbol'][1:]: f['va'] for f in functions}
    addresses['sub_004032C4'] = 0x4032c4
    # The registration functions already have domain names. No table contents
    # are inspected or included in these comments.
    addresses.update({'ct_validate_module': 0x40e8e0,
                      'ct_derive_key': 0x40e933, 'ct_find_code': 0x40e977})
    descriptions = {}
    for match in re.finditer(r'/\*\s*000([2-7]):([0-9a-fA-F]{4}):\s*(.*?)\*/', source, re.S):
        key = 'sub_0%s_%s' % (match[1], match[2].lower())
        description = ' '.join(match[3].split())
        descriptions[key] = description[:1].upper() + description[1:]
    descriptions.update({
        'ct_flush_all': 'Send the buffered output to everyone in the game.',
        'ct_flush_others': 'Send the buffered output to the other players.',
        'ct_terrain_property': 'Look up the cover provided by this terrain.',
        'ct_at_target': 'Test whether this province is the neutral zone.',
        'ct_condition': 'Describe a percentage using the four province ratings.',
        'sub_004032C4': 'Send the nation report through the NT message service.',
    })
    candidates = '|'.join(re.escape(n) for n in addresses)
    pattern = re.compile(r'^(?:static\s+)?(?:void|int|short|long|char)\b[^;{}\n]*?\b('
                         + candidates + r')\s*\([^;{}]*\)\s*\n\{', re.M)
    def note(match):
        from symbol_names import FUNCTION_DESCRIPTIONS
        name = match[1]
        canonical = names.get(name, name)
        description = FUNCTION_DESCRIPTIONS.get(canonical, descriptions.get(
            name, canonical.replace('_', ' ').capitalize() + '.'))
        description = description.rstrip('.') + '.'
        return ('/* ' + description + '\n'
                ' * Original address: 0x%08X.\n */\n' % addresses[name] + match.group())
    return pattern.sub(note, source)


def _metrics(kind, pack):
    """Size/alignment with union support, using the existing Borland type model."""
    if kind[0] == 'arr':
        size, alignment = _metrics(kind[1], pack)
        return size * kind[2], alignment
    if kind[0] != 'struct':
        return typed_data.size_of(kind, pack), typed_data.align_of(kind, pack)
    fields, size, alignment = _layout(kind[1], pack)
    return size, alignment


def _layout(record, pack):
    fields, pos, widest = [], 0, 1
    for name, kind in record.members:
        size, alignment = _metrics(kind, pack)
        widest = max(widest, alignment)
        offset = 0 if record.union else (pos + alignment - 1) // alignment * alignment
        fields.append((offset, name, kind))
        pos = max(pos, size) if record.union else offset + size
    return fields, (pos + widest - 1) // widest * widest, widest


def _masked(source):
    return re.sub(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|/\*.*?\*/|//[^\n]*',
                  lambda m: ''.join('\n' if c == '\n' else ' ' for c in m.group()),
                  source, flags=re.S)


def member_offsets(source):
    """Annotate each declared member, including nested union/structure views.

    Insert comments rather than reprinting declarations: function pointer
    signatures, signedness, array extents and comma order stay verbatim.
    """
    db = typed_data.TypeDB(int_size=4, default_pack=1)
    for header in ('common.h', 'nt.h'):
        db.read((Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'src' / header).read_text())
    db.read(source)
    masked = _masked(source)
    additions = []
    unknown_names = {}
    records = []

    def close_brace(opening):
        depth = 1
        cursor = opening + 1
        while depth:
            depth += (masked[cursor] == '{') - (masked[cursor] == '}')
            cursor += 1
        return cursor - 1

    def annotate(opening, closing, record, base=0):
        fields, size, alignment = _layout(record, record.pack)
        records.append((record.ref, size, [(o, n, _metrics(k, record.pack)[0]) for o, n, k in fields]))
        cursor = opening + 1
        for offset, name, kind in fields:
            nested = typed_data.element(kind)
            # Anonymous record declarations precede their member's name.
            if nested[0] == 'struct' and not nested[1].ref:
                inner = masked.index('{', cursor, closing)
                end = close_brace(inner)
                annotate(inner, end, nested[1], base + offset)
                cursor = end + 1
            match = re.search(r'\b' + re.escape(name) + r'\b', masked[cursor:closing])
            if not match:
                raise ValueError('cannot locate member %s in %s' % (name, record.ref))
            at = cursor + match.start()
            additions.append((at, '/* +0x%02X */ ' % offset))
            if re.fullmatch(r'(?:unknown_?|reserved)[0-9a-fA-F]+', name):
                # These cells are unread in every shard. Keep an honest NT
                # offset instead of inventing a purpose from the DOS offset.
                new = 'unk_0x%02X' % offset
                unknown_names[name] = new
            cursor = at + len(name)

    occupied_until = 0
    for match in re.finditer(r'\b(struct|union)\s*(\w+\s*)?\{', masked):
        if match.start() < occupied_until:
            continue
        opening = match.end() - 1
        closing = close_brace(opening)
        occupied_until = closing + 1
        tag = (match[2] or '').strip()
        alias = re.match(r'\s*(\w+)\s*;', masked[closing + 1:])
        kind = db.typedefs.get(alias[1]) if alias else None
        record = db.structs.get(tag, [None])[-1] if tag else None
        if record is None and kind and kind[0] == 'struct':
            record = kind[1]
        if record is None:
            raise ValueError('unparsed record declaration at line %d' % (source.count('\n', 0, opening) + 1))
        annotate(opening, closing, record)
    # Never quietly relabel a live, unexplained field.
    for name in unknown_names:
        if re.search(r'(?:->|\.)\s*' + re.escape(name) + r'\b', masked):
            raise ValueError('read/write of unexplained member ' + name)
    for at, comment in sorted(additions, reverse=True):
        if at and not source[at - 1].isspace():
            comment = ' ' + comment
        source = source[:at] + comment + source[at:]
    return rename_identifiers(source, unknown_names)


def humanize(source):
    from symbol_names import FUNCTION_NAMES
    from canonical_members import canonicalize
    source = canonicalize(source)
    source = function_notes(source, FUNCTION_NAMES)
    source = rename_identifiers(source, FUNCTION_NAMES)
    def quirks(match):
        comment = match.group()
        if '(sic)' not in comment and re.search(
                r'expression reuse|imported-selector ABI|original temporary locations|'
                r'three distinct diagnostic exits|calibrated command-line flags|'
                r'base array.s selector', comment):
            return comment[:-2].rstrip() + ' (sic). */'
        return comment
    source = re.sub(r'/\*.*?\*/', quirks, source, flags=re.S)
    source = source.replace('Check recovered offsets under the actual 16-bit compiler.',
                            'Keep the recovered record offsets under BCC32 (sic).')
    source = source.replace('unknown fields remain explicit', 'unread fields retain offset names')
    return member_offsets(source)
