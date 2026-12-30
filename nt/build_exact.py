"""Build the byte-exact INFCT.DLL from C with the original Borland tools.

Inputs are the SEG*.C units written by group_code.py and the sources written
by make_exact_sources.py. Every step is BCC32, TLIB, IMPLIB or TLINK32 under
headless Wine; the final link runs on a private Wine session clock so the
linker stamps the archived PE time. Nothing is patched after the link.
"""
from pathlib import Path
import argparse
import os
import shutil
import subprocess
import sys
import time

import pefile

from group_code import CALIBRATION, FUNCTIONS, UNITS, compile_unit
from symbol_names import FUNCTION_NAMES
from humanize_sources import humanize

HERE = Path(__file__).resolve().parent
ROOT = Path.home().joinpath('agent/dedos')
BC = Path.home().joinpath('agent/dedos/research/nt-gsbl/toolchain/BC5')
TARGET = Path(os.environ.get('INFCT_NT_DLL',
    str(Path.home().joinpath('agent/dedos') / 'rmbbs/oracle/byo-modules/cybertank/nt/INFCTW3N/payload/INFCT.DLL')))
FAKETIME_LIB = Path(
    '/home/retroreverse/agent/dedos/research/elwynor-rebuilds/ezedmpst/classic/EZEDMPST/libfaketime.so.1')
PREFIX = HERE / 'faketime-prefix'
HEADLESS = dict(os.environ, DISPLAY='', SDL_VIDEODRIVER='dummy',
                SDL_AUDIODRIVER='dummy', WINEDEBUG='-all',
                WINEDLLOVERRIDES='winemenubuilder.exe=d;winedbg.exe=d')
# The SDK headers of this release spell the record calls as the dfa* imports.
SDK_NAMES = {
    'setbtv': 'dfaSetBlk', 'qrybtv': 'dfaQuery', 'updbtv': 'dfaUpdate',
    'insbtv': 'dfaInsert', 'delbtv': 'dfaDelete', 'clsbtv': 'dfaClose',
    'absbtv': 'dfaAbs', 'qnpbtv': 'dfaQueryNP', 'invbtv': 'dfaInsertV',
    'upvbtv': 'dfaUpdateV',
}
# Module objects: output stem, source, and the group_code.py unit it carries.
MODULES = [('M2', 'U2.C', 'SEG2'), ('M3', 'SEG3.C', 'SEG3'),
           ('M4', 'SEG4.C', 'SEG4'), ('M5', 'SEG5.C', 'SEG5'),
           ('M6', 'SEG6.C', 'SEG6'), ('M7', 'U7.C', 'SEG7')]
IMPORTS = [(b'WGSERVER.EXE', 'WGSX'), (b'galgsbl.dll', 'GALX'),
           (b'GALME.dll', 'GALMEX')]
# Each object either carries bytes in a segment or follows an aligned end.
LINK_OBJECTS = ['M2', 'XDATA', 'NT_REPORT', 'M3', 'XBSS', 'M4', 'M5', 'M6', 'M7']
LINK_LIBRARIES = ['WGSX', 'GALX', 'GALMEX', 'REG']


def win(path):
    return 'Z:' + str(Path(path).resolve()).replace('/', '\\')


def run(args, env, timeout=120):
    return subprocess.run(args, cwd=HERE, env=env, text=True,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          timeout=timeout)


def tool(name, args, env, log):
    result = run(['wine', str(BC / 'BIN' / name), *args], env)
    (HERE / log).write_text(result.stdout)
    if result.returncode:
        raise RuntimeError(f'{name} exited {result.returncode}: {result.stdout[-1500:]}')
    print(name, log, 'exit 0')


def compile_c(source, stem, flags, env):
    tool('BCC32.EXE', ['-c', '-3', '-Od', '-k-', *flags,
                       '-I' + win(BC / 'INCLUDE'),
                       '-o' + win(HERE / (stem + '.OBJ')), win(source)],
         env, stem + '.LOG')


def import_names(dll):
    pe = pefile.PE(str(TARGET))
    return sorted(entry.name.decode()
                  for group in pe.DIRECTORY_ENTRY_IMPORT
                  if group.dll.lower() == dll.lower()
                  for entry in group.imports)


def build_objects():
    env = dict(HEADLESS, WINEPREFIX=str(HERE / 'wineprefix'),
               TEMP=win(HERE), TMP=win(HERE))
    subprocess.run([sys.executable, '-B', str(HERE / 'make_code_aliases.py')],
                   check=True, cwd=HERE)
    for name, bounds in UNITS.items():
        compile_unit(name, *bounds, compile=False)
    for name in ('common.h', 'nt.h'):
        (HERE / name).write_text(humanize((ROOT / 'src' / name).read_text()))
    (HERE / 'NT_REPORT.C').write_text(humanize((ROOT / 'src/nt_report.c').read_text()))
    subprocess.run([sys.executable, '-B', str(HERE / 'make_exact_sources.py')],
                   check=True, cwd=HERE)
    subprocess.run([sys.executable, '-B', str(HERE / 'verify_humanization.py')],
                   check=True, cwd=HERE)
    for stem, source, unit in MODULES:
        start, end = UNITS[unit]
        flags = ['-DCT_BUILD_' + FUNCTION_NAMES.get(f['dos_symbol'][1:], f['dos_symbol'][1:]) for f in FUNCTIONS
                 if start <= f['va'] < end and f['dos_symbol'][1:] not in CALIBRATION]
        flags += [f'-D{old}={new}' for old, new in SDK_NAMES.items()]
        compile_c(HERE / source, stem, ['-I' + win(ROOT / 'src'), *flags], env)
        # The object verifier must inspect the very contributions we link.
        shutil.copyfile(HERE / (stem + '.OBJ'), HERE / (unit + '.OBJ'))
    compile_c(HERE / 'NT_REPORT.C', 'NT_REPORT', ['-I' + win(ROOT / 'src')], env)
    compile_c(HERE / 'XDATA.C', 'XDATA', ['-a1'], env)
    compile_c(HERE / 'XBSS.C', 'XBSS', ['-a1'], env)
    compile_c(HERE / 'REG.C', 'REG', [], env)
    (HERE / 'REG.LIB').unlink(missing_ok=True)
    tool('TLIB.EXE', ['REG.LIB', '+REG.OBJ'], env, 'REGLIB.LOG')
    for dll, stem in IMPORTS:
        (HERE / (stem + '.DEF')).write_text(
            '\n'.join(['LIBRARY ' + dll.decode(), 'EXPORTS'] +
                      ['    ' + name for name in import_names(dll)]) + '\n')
        (HERE / (stem + '.LIB')).unlink(missing_ok=True)
        tool('IMPLIB.EXE', [stem + '.LIB', stem + '.DEF'], env, stem + '.LOG')
    (HERE / 'INFCT.DEF').write_text(
        'LIBRARY INFCT\nEXPORTS\n'
        '    _init__infct=_init__infct @1\n'
        '    __DebuggerHookData @2\n')


def link():
    objects = [BC / 'LIB/C0D32.OBJ'] + [HERE / (name + '.OBJ') for name in LINK_OBJECTS]
    libraries = [BC / 'LIB/CW32MTI.LIB', BC / 'LIB/IMPORT32.LIB']
    libraries += [HERE / (name + '.LIB') for name in LINK_LIBRARIES]
    (HERE / 'EXACT.RSP').write_text(
        '-V3.10 -Tpd -ap -m -L' + win(BC / 'LIB') + ' ' +
        '+'.join(win(path) for path in objects) + ',' +
        win(HERE / 'infct.DLL') + ',' + win(HERE / 'infct.MAP') + ',' +
        '+'.join(win(path) for path in libraries) + ',' +
        win(HERE / 'INFCT.DEF') + '\n')
    assert FAKETIME_LIB.exists()
    normal = dict(HEADLESS, WINEPREFIX=str(PREFIX), TZ='UTC')
    if not (PREFIX / 'system.reg').exists():
        result = run(['wineboot', '-u'], normal)
        if result.returncode:
            raise RuntimeError(result.stdout[-1200:])
    run(['wineserver', '-k'], normal, 20)
    fake = dict(normal, LD_PRELOAD=str(FAKETIME_LIB),
                FAKETIME='1998-07-24 00:59:38',
                FAKETIME_DONT_FAKE_MONOTONIC='1')
    subprocess.Popen(['wineserver', '-p'], cwd=HERE, env=fake,
                     stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                     start_new_session=True)
    time.sleep(1)
    try:
        (HERE / 'infct.DLL').unlink(missing_ok=True)
        result = run(['wine', str(BC / 'BIN/TLINK32.EXE'),
                      '@' + win(HERE / 'EXACT.RSP')], fake, 90)
        (HERE / 'EXACT.LOG').write_text(result.stdout)
        print('TLINK32 exit', result.returncode,
              'errors', result.stdout.count('Error:'),
              'warnings', result.stdout.count('Warning:'))
        if result.returncode:
            raise RuntimeError(result.stdout[-1500:])
    finally:
        run(['wineserver', '-k'], fake, 20)
    stamp = pefile.PE(str(HERE / 'infct.DLL')).FILE_HEADER.TimeDateStamp
    print('PE timestamp', hex(stamp))


def clean():
    """Remove every generated C/header, object, library and link output."""
    for pattern in ('SEG*.C', 'U[27].C', 'XDATA.C', 'XBSS.C', 'REG.C',
                    'NT_REPORT.C', 'common.h', 'nt.h', 'CODE_ALIASES.H', 'IMPORT_ALIASES.H',
                    '*.OBJ', '*.LIB', '*.DEF', '*.MAP', 'infct.DLL'):
        for path in HERE.glob(pattern):
            path.unlink()


def main(clean_first=False):
    if clean_first:
        clean()
    build_objects()
    link()
    return subprocess.run([sys.executable, '-B', str(HERE / 'verify_exact.py')],
                          cwd=HERE).returncode


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clean', action='store_true', help='delete all generated build inputs and outputs first')
    raise SystemExit(main(parser.parse_args().clean))
