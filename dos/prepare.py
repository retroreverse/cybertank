"""Write the build inputs of INFCT.DLL (Cybertank 2.0, Worldgroup 3 DOS): INC.CFG, BUILD.LNK, RUN.BAT and the
staged vendor files.  The C sources and CYBTANK.H are kept by hand and are not touched."""
from hashlib import sha256
from pathlib import Path
import io, os, shutil, time, zipfile

HERE = Path(__file__).resolve().parent
DEDOS = Path.home().joinpath('agent/dedos')
SDK = Path.home().joinpath('agent/wgmod/wg312-recovery/older-cd/dos/unpacked/GALSRC')     # Worldgroup 3.00 DOS SDK
REF_ZIP = Path.home().joinpath('Claude/ibw/bbs/software/MAJORBBS-WORLDGROUP/2 Modules/Games/Cybertank/Cybertank 2.0 DOS.zip')
DLL = HERE / 'orig/INFCT.DLL'
SHA = '1bec69614c338cbf175d1fd8a492d0d5c6ef7e444d1e2215504b71d73c679086'
OBJECTS = ['G02', 'G03', 'G04', 'G05', 'G06', 'G07', 'G08']        # link order = code segments 2 to 8
DEFS = ['WGSERVER', 'GALGSBL', 'GALME']
# The start-up object of the Worldgroup 3 kit (bc5\lib\c0phdll.obj) is lost; this is the workspace's
# reconstruction of it, with the empty far-data segment that Borland's C0DL.OBJ declares as well.
C0ASM = DEDOS / 'research/dos-gsbl-wg3/src96/c0wgdll.asm'
C0ASM_SHA = 'c587051caa0e38f11fb90a87581c01d3baf27420454e570415761a2f93fed540'
C0OBJ_SHA = '959d1e6cc70f0b7c10cfc3461109d8a2908623a92d3e404bd52ac58fe929f918'
FARORDER = "FARORDER segment word public 'FAR_DATA' ; LLM-RESTORED\nFARORDER ends                   ; LLM-RESTORED\n"
C0ASM_TIME = (2026, 12, 11, 8, 38, 56, 0, 0, -1)                   # TASM stores the file time in the object
# GCRULES.MAK of the SDK, OS=DOS MODEL=P
CFIG = ['-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt', '-K -c -Ob -Oe -Os -k- -Ol -Op',
        '-w-sus -w-sig -w-pin -w-pro -g0']


def put(name, lines):
    (HERE / name).write_bytes(('\r\n'.join(lines) + '\r\n').encode('ascii'))


def parse_def(src, defined=('GCDOS',)):
    """Resolve the #ifdef blocks of the SDK's .DEF templates (one template serves all systems)."""
    out, live = [], [True]
    for line in src.read_text('cp437').splitlines():
        word = line.split()
        if word[:1] == ['#ifdef']: live.append(live[-1] and word[1] in defined)
        elif word[:1] == ['#ifndef']: live.append(live[-1] and word[1] not in defined)
        elif word[:1] == ['#else']: live[-1] = live[-2] and not live[-1]
        elif word[:1] == ['#endif']: live.pop()
        elif line.startswith('#'): raise ValueError(line)
        elif live[-1]: out.append(line.rstrip())
    assert len(live) == 1
    return out


def reference():
    with zipfile.ZipFile(REF_ZIP) as outer, zipfile.ZipFile(io.BytesIO(outer.read('INFCT.ZIP'))) as inner:
        data = inner.read('INFCT.DLL')
        (HERE / 'INFCTMSG.MSG').write_bytes(inner.read('INFCTMSG.MSG'))     # source of the message numbers
    assert sha256(data).hexdigest() == SHA, 'reference DLL changed'
    DLL.parent.mkdir(exist_ok=True)
    if not DLL.exists() or DLL.read_bytes() != data: DLL.write_bytes(data)


def main():
    reference()
    for name in DEFS: put(name + '.DEF', parse_def(SDK / f'SRC__DLIBDOS.ZIP/DLIB/{name}.DEF'))
    shutil.copyfile(SDK / 'SRC__DLIBDOS.ZIP/DLIB/NODEF.DEF', HERE / 'NODEF.DEF')
    shutil.copyfile(DEDOS / 'research/dos-ico/toolchain/PHAR312/BC4/LIB/PHAPI.LIB', HERE / 'PHAPI.LIB')
    shutil.copyfile(SDK / 'SRC__TOOLSDOS.ZIP/WGTOOLS/WGSMSX.EXE', HERE / 'WGSMSX.EXE')
    raw = C0ASM.read_bytes(); assert sha256(raw).hexdigest() == C0ASM_SHA
    text = raw.decode('ascii').replace('\r\n', '\n')
    put('C0WGDLL.ASM', text.replace('_TEXT   ends\n', '_TEXT   ends\n' + FARORDER, 1).removesuffix('\n').split('\n'))
    os.utime(HERE / 'C0WGDLL.ASM', (time.mktime(C0ASM_TIME),) * 2)
    put('INC.CFG', CFIG + ['-Is:\\;c:\\;b:\\include;p:\\inc'])
    put('BUILD.LNK', ['C0WGDLL.OBJ P:\\BC4\\LIB\\FPDMY.OBJ +'] + [o + ' +' for o in OBJECTS[:-1]] + [OBJECTS[-1], 'INFCT.DLL', 'INFCT.MAP',
        'PHAPI WGSERVER GALGSBL GALME B:\\LIB\\MATHH /m /n /s /Twd', 'NODEF.DEF'])
    bat = ['@echo off', 'path b:\\bin;i:\\bin']
    bat += ['WGSMSX INFCTMSG.MSG nul INFCTMSG.H > MSX.LOG']
    bat += [f'b:\\bin\\bcc @INC.CFG {o}.C > {o}.LOG' for o in OBJECTS]
    bat += [f'b:\\bin\\implib {d}.LIB {d}.DEF >> IMPLIB.LOG' for d in DEFS]
    bat += ['i:\\bin\\tasm /m2 C0WGDLL.ASM > TASM.LOG', 'b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done', ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    put('RUN.BAT', bat)


if __name__ == '__main__':
    main()
