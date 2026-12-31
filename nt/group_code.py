"""Compile target-order Cybertank code contributions with the original BCC32.

This experiment writes only under build/whole-dll. The existing per-function
objects and strict verifier remain untouched.
"""
from pathlib import Path
import json
import os
import re
import subprocess
import sys
from resolve_data_aliases import transform
from symbol_names import name_globals, name_members
from symbol_names import FUNCTION_NAMES
from humanize_sources import humanize

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
SRC = ROOT / 'src'
BC = Path(os.environ.get('RETRO_WORKSPACE', '.')) / 'research/nt-gsbl/toolchain/BC5'
FUNCTIONS = json.loads((ROOT / 'analysis/correspondence.json').read_text())['functions']
UNITS = {
    'SEG2': (0x40115c, 0x4032c4),
    'SEG3': (0x40336c, 0x404d1c),
    'SEG4': (0x404d1c, 0x406260),
    'SEG5': (0x406260, 0x40734c),
    'SEG6': (0x40734c, 0x4089ac),
    'SEG7': (0x4089ac, 0x40e560),
}
CALIBRATION = {
    'sub_05_0179': 'sub_0040636F',
    'sub_05_020e': 'sub_004063E4',
    'sub_05_02af': 'sub_00406463',
    'sub_05_0421': 'sub_00406551',
    'sub_05_0508': 'sub_00406606',
}


def win(path):
    return 'Z:' + str(Path(path).resolve()).replace('/', '\\')


def guard_end(lines, start):
    depth = 0
    for i in range(start, len(lines)):
        directive = lines[i].lstrip()
        if re.match(r'#\s*(?:if|ifdef|ifndef)\b', directive):
            depth += 1
        elif re.match(r'#\s*endif\b', directive):
            depth -= 1
            if depth == 0:
                return i + 1
    raise ValueError('unterminated function guard')


def calibration_body(original, replacement):
    source = (SRC / 'calibration.c').read_text()
    match = re.search(r'^(?:void|int|char\s*\*)\s*' + original + r'\s*\(', source, re.M)
    if not match:
        raise ValueError(original)
    opening = source.index('{', match.end())
    depth = 0
    for i in range(opening, len(source)):
        if source[i] == '{':
            depth += 1
        elif source[i] == '}':
            depth -= 1
            if depth == 0:
                body = source[match.start():i + 1]
                break
    else:
        raise ValueError('unterminated calibration body')
    body = body.replace(original, replacement)
    for old, new in [
        ('NtUser', 'P3User'), ('ct_users', 'p3_users'),
        ('ct_buffer_index', 'p3_buffer_index'), ('ct_buffers', 'p3_buffers'),
        ('ct_bots', 'p3_bots'), ('ct_other', 'p3_other'),
        ('class_id', 'class'),
    ]:
        body = re.sub(r'\b' + old + r'\b', new, body)
    return body + '\n'


def prepare_part(part, selected, reorder=True, unit=None):
    source = name_members(part, (SRC / part).read_text())
    if part == 'part04.c':
        # The isolated switch selector controlled only which functions were
        # compiled; the whole contribution needs both sides in source order.
        source = source.replace('#ifndef PART04_SWITCH_ONLY', '#if 1')
        source = source.replace('#ifdef PART04_SWITCH_ONLY', '#if 1')
    if part == 'part05.c':
        source = source.replace('#pragma codeseg P05_SEG6', '')
        source = source.replace('#pragma codeseg P05_SEG7', '')
    if part == 'part06.c':
        lines = source.splitlines(keepends=True)
        for i, line in enumerate(lines):
            if line.strip() == '#ifdef CT_BUILD_sub_07_399c':
                end = guard_end(lines, i)
                lines[end:end] = [
                    '#undef ct06_text_0aee\n',
                    '#undef ct06_text_0af3\n',
                    '#undef ct06_text_0be0\n',
                ]
                break
        source = ''.join(lines)
    if part == 'part03.c' and unit == 'SEG4':
        source = re.sub(r'\busrptr\b', 'p3_usrptr', source)
        source = source.replace('struct p3_header_user', 'struct user')
    if part == 'part03.c':
        lines = source.splitlines(keepends=True)
        for name, original in CALIBRATION.items():
            marker = '#ifdef CT_BUILD_' + name
            for i, line in enumerate(lines):
                if line.strip() == marker:
                    end = guard_end(lines, i)
                    lines[i:end] = [calibration_body(original, name)]
                    break
            else:
                raise ValueError(marker)
        source = ''.join(lines)

    if not reorder:
        return source
    # Reorder guarded definitions within this part at the target addresses.
    # Non-selected guards remain in their original slots as declarations.
    order = {f['dos_symbol'][1:]: f['va'] for f in selected}
    lines = source.splitlines(keepends=True)
    blocks = []
    i = 0
    while i < len(lines):
        m = re.match(r'#ifdef CT_BUILD_(\w+)\s*$', lines[i])
        if m and m.group(1) in order:
            end = guard_end(lines, i)
            blocks.append((i, end, m.group(1), lines[i:end]))
            i = end
        else:
            i += 1
    sorted_blocks = sorted(blocks, key=lambda x: order[x[2]])
    for original, replacement in zip(reversed(blocks), reversed(sorted_blocks)):
        lines[original[0]:original[1]] = replacement[3]
    return ''.join(lines)


def ordered_part(part, selected, unit):
    """Hoist declarations and retain each routine's original macro context."""
    source = prepare_part(part, selected, False, unit)
    lines = source.splitlines(keepends=True)
    wanted = {f['dos_symbol'][1:] for f in selected}
    preamble = []
    bodies = {}
    states = {}
    macros = {}
    all_macros = set()
    i = 0
    while i < len(lines):
        m = re.match(r'#ifdef CT_BUILD_(\w+)\s*$', lines[i])
        if m:
            end = guard_end(lines, i)
            if m.group(1) in wanted:
                depth = 0
                alternate = None
                for j in range(i, end):
                    directive = lines[j].lstrip()
                    if re.match(r'#\s*(?:if|ifdef|ifndef)\b', directive):
                        depth += 1
                    elif re.match(r'#\s*endif\b', directive):
                        depth -= 1
                    elif depth == 1 and re.match(r'#\s*else\b', directive):
                        alternate = j
                        break
                if alternate is None:
                    raise ValueError('no prototype branch for ' + m.group(1))
                states[m.group(1)] = dict(macros)
                bodies[m.group(1)] = ''.join(lines[i + 1:alternate])
                preamble.extend(lines[alternate + 1:end - 1])
            else:
                preamble.extend(lines[i:end])
            i = end
            continue
        line = lines[i]
        define = re.match(r'^#define\s+(\w+)', line)
        undef = re.match(r'^#undef\s+(\w+)', line)
        if define:
            macros[define.group(1)] = line
            all_macros.add(define.group(1))
        elif undef:
            macros.pop(undef.group(1), None)
            all_macros.add(undef.group(1))
        preamble.append(line)
        i += 1
    return ''.join(preamble), bodies, states, all_macros


def compile_unit(name, start, end, compile=True):
    selected = [f for f in FUNCTIONS if start <= f['va'] < end]
    parts = list(dict.fromkeys(f['source'] for f in selected))
    source = '#include "CODE_ALIASES.H"\n#include "IMPORT_ALIASES.H"\n'
    ordered = name in ('SEG4', 'SEG7')
    ordered_bodies = {}
    ordered_states = {}
    ordered_macros = set()
    for part in parts:
        these = [f for f in selected if f['source'] == part]
        if part == 'part01.c':
            source += '#define PART01_SEGMENT %d\n' % (2 if start < 0x40336c else 3)
        elif part == 'part03.c':
            source += '#define PART03_SEGMENT %d\n' % (4 if start < 0x406260 else 5)
        elif part == 'part04.c':
            source += '#define PART04_SEG %d\n' % (5 if start < 0x40734c else 6)
        if ordered:
            preamble, bodies, states, macros = ordered_part(part, these, name)
            source += preamble + '\n'
            ordered_bodies.update(bodies)
            ordered_states.update(states)
            ordered_macros.update(macros)
        else:
            source += prepare_part(part, these, True, name) + '\n'
        for macro in ('PART01_SEGMENT', 'PART03_SEGMENT', 'PART04_SEG'):
            source += '#undef ' + macro + '\n'
        if part == 'part06.c':
            source += '#undef margc\n#undef margv\n#undef isalpha\n'
    if ordered:
        if name == 'SEG7':
            source += ('#define p05_session ((P05Session *)usrptr)\n'
                       '#define ct_session ((CtSession07 *)usrptr)\n'
                       '#define p05_owner ((char *)usaptr)\n'
                       '#define ct06_account ((char *)usaptr)\n'
                       '#define ct_user_name ((char *)usaptr)\n')
        for f in selected:
            symbol = f['dos_symbol'][1:]
            if symbol not in ordered_bodies:
                raise ValueError('missing selected body: ' + symbol)
            for macro in sorted(ordered_macros):
                source += '#undef ' + macro + '\n'
            source += ''.join(ordered_states[symbol].values())
            if name == 'SEG4':
                source += '#define p3_usrptr usrptr\n'
            source += ordered_bodies[symbol] + '\n'
    # Alias names can describe the same routine through different shard-local
    # record types. Keep the first compatible prototype in each combined unit.
    duplicate_prototypes = {
        'SEG3': ('sub_05_062e', 'sub_05_0ac4'),
        'SEG6': ('p05_damage', 'p05_destroy'),
        'SEG7': ('ct06_distance', 'ct06_bearing'),
    }
    for alias in duplicate_prototypes.get(name, ()):
        source = re.sub(
            r'^\s*(?:extern\s+)?(?:int|void)\s+' + alias +
            r'\s*\([^;\n]*\);[ \t]*\n', '', source, flags=re.M)
    if name == 'SEG7':
        source = source.replace(
            'extern __declspec(dllimport) unsigned char  ct06_ctype[];',
            'extern __declspec(dllimport) char  ct06_ctype[];')
    source = name_globals(transform(source, [f['dos_symbol'][1:] for f in selected]))
    path = HERE / (name + '.C')
    path.write_text(humanize(source))
    if not compile:
        return 0
    flags = ['-DCT_BUILD_' + FUNCTION_NAMES.get(f['dos_symbol'][1:], f['dos_symbol'][1:]) for f in selected
             if f['dos_symbol'][1:] not in CALIBRATION]
    cmd = ['wine', str(BC / 'BIN/BCC32.EXE'), '-c', '-3', '-Od', '-k-',
           '-I' + win(BC / 'INCLUDE'), '-I' + win(SRC), *flags,
           '-o' + win(HERE / (name + '.OBJ')), win(path)]
    env = dict(os.environ, DISPLAY='', SDL_VIDEODRIVER='dummy',
               SDL_AUDIODRIVER='dummy', WINEDEBUG='-all',
               WINEDLLOVERRIDES='winemenubuilder.exe=d;winedbg.exe=d',
               WINEPREFIX=str(HERE / 'wineprefix'), TEMP=win(HERE), TMP=win(HERE))
    result = subprocess.run(cmd, cwd=HERE, env=env, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            timeout=120)
    (HERE / (name + '.LOG')).write_text(result.stdout)
    print(name, 'functions', len(selected), 'parts', ','.join(parts),
          'exit', result.returncode)
    if result.returncode:
        print(result.stdout[-2000:])
    return result.returncode


if __name__ == '__main__':
    subprocess.run([sys.executable, '-B', str(HERE / 'make_code_aliases.py')],
                   check=True, cwd=HERE)
    raise SystemExit(sum(bool(compile_unit(name, *bounds)) for name, bounds in UNITS.items()))
