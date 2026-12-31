"""Generate the whole-DLL build inputs for INFCT.DLL (Cybertank) in build/whole-dll/.

    python3 build/whole-dll/prepare.py

Writes G02.C .. G08.C (one per original object: its functions in address order, from the
verified shards), D09.C .. D14.C and D23.C (the module data segments as C initialisers),
PAD.C, INFCT.DEF, the kernel import DEFs, BUILD.LNK and RUN.BAT.
src/ and build/partNN are only read; stage/ holds the copies the generator parses.
"""
import os
import json, re, struct, sys
from hashlib import sha256
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get('RETRO_WORKSPACE', '.'))
sys.path.insert(0, str(HERE / 'gen'))
import canon, names, wholedll, implib

DEDOS = Path(os.environ.get('RETRO_WORKSPACE', '.'))
TOOL = DEDOS / 'research/mbbs-62-td/toolchain'
SDK = DEDOS / 'research/wg200-patches/work/base200/src'
BCINC = TOOL / 'BC31/INCLUDE'
WGLIB = DEDOS / 'research/rsy-100p1/toolchain/WG20DLIB'
# The target is the vendor's own INFCT.DLL (1994-10-15), taken from ISVJAB/infct.zip into
# orig-uncracked/ (read only).  The shards in src/ were verified against the TRM-CBTK copy, which
# differs in one thing: its registration table has 13 records (all digit tables zero) where the
# vendor's has 12.  RETARGET lists what that changes in the staged copy of part07.
DLL = HERE / 'orig-uncracked/INFCT.DLL'                                        # read only
SHA = 'b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3'
TRM_DLL = DEDOS / 'rmbbs/oracle/byo-modules/cybertank/dos/TRM-CBTK/INFCT.DLL'  # the earlier target
TRM_SHA = 'da344568e0c47006e52cc981c458a3d13be4b01aeb3d720440636809d44e0801'
RECORDS = 12                    # registration records in the vendor DLL (TRM-CBTK: 13)
RETARGET = {
    'part07': [('extern CtPasswordRecord near password_records[13];', f'extern CtPasswordRecord near password_records[{RECORDS}];'),
               ('sub_08_00b4(name, password_records, 13)', f'sub_08_00b4(name, password_records, {RECORDS})'),
               # the record's second pointer and its ten rows of ten characters
               ('unsigned char unknown_04[4];\n    unsigned char digits[100];', 'char far *description;\n    char matrix[10][10];'),
               ('record->digits[row * 10 + digit]', 'record->matrix[row][digit]')],
    # Data segment 11 holds five 18-byte records at 0158 (short name, name, three numbers, price)
    # and the 60-byte presets from 01B2.  Two shards name them from inside a record (015C and
    # 01B0, with structures shifted to fit); named at their starts they cut no record in two.
    'part02': [('char far *description; char unknown08[6]; long price; } Accessory;', 'char far *description; int power, range, unknown; long price; } Accessory;'),
               ('typedef struct { char unknown00[6]; int hull, armor, unknown24, engine;', 'typedef struct { char far *name; int hull, armor, unknown24, engine;'),
               ('long price; char unknown3a[2]; } Preset;', 'long price; int probability, unknown3a; } Preset;'),
               ('/* 000b:01b0 */', '/* 000b:01b2 */')],
    'part03': [('typedef struct {char far *name; short power, range, unknown; long price; short extra[2];} P3WeaponType;',
                'typedef struct {char far *short_name; char far *name; short power, range, unknown; long price;} P3WeaponType;')],
}
# (shard, symbol): (address in its map, address of the record it lies in)
MOVED = {('part02', '_presets'): ((11, 0x1B0), (11, 0x1B2)),
         ('part03', '_p3_weapon_types'): ((11, 0x15C), (11, 0x158))}
FLAGS = '-c -ml -2 -O1 -Z- -W-'
STAGE = HERE / 'stage'

# lines of the shards that only arrange how the SDK headers are read; the generator reads the
# headers once per translation unit and arranges the same thing there (see Project.pre_include)
SDK_RENAME = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+(?:ct_sdk_|p3_header_)(\w+)[ \t]*$', re.M)


def import_name(imports, module, ordinal):
    name = ordinal[5:] if isinstance(ordinal, str) else imports[(module, ordinal)]
    return name[1:].lower() if name.startswith('_') else name.lower()


def stage(imports):
    """Copies of the shards for the generator: same functions, token for token; the lines that
    hide SDK declarations around the SDK includes are dropped (the generator does that itself),
    and the maps are brought to one shape."""
    STAGE.mkdir(exist_ok=True)
    for old in STAGE.glob('*'): old.unlink()
    src = ROOT / 'src'
    text = (src / 'common.h').read_text(encoding='latin1').replace('\r\n', '\n')
    for line in ('#define extern extern far\n', '#undef extern\n', '#define usrnum ct_sdk_usrnum\n', '#undef usrnum\n'):
        assert line in text, line
        text = text.replace(line, '', 1)
    (STAGE / 'common.h').write_text(text, encoding='latin1')
    for n in range(1, 8):
        sid = f'part{n:02}'
        text = (src / f'{sid}.c').read_text(encoding='latin1').replace('\r\n', '\n')
        hidden = [m.group(1) for m in SDK_RENAME.finditer(text) if m.group(1) == m.group(2)]
        text = SDK_RENAME.sub(lambda m: '' if m.group(1) == m.group(2) else m.group(0), text)
        for h in hidden:
            text, k = re.subn(r'^[ \t]*#[ \t]*undef[ \t]+%s[ \t]*$' % re.escape(h), '', text, count=1, flags=re.M)
            assert k == 1, (sid, h)
        text = text.replace('p3_header_', '')
        # part03's verifier-only context (copies of part02 functions); never part of the build
        text = text.replace('#include "context.h"\n', '\n')
        for old, new in RETARGET.get(sid, ()):
            assert text.count(old) == 1, (sid, old)
            text = text.replace(old, new)
        (STAGE / f'{sid}.c').write_text(text, encoding='latin1')
        m = json.loads((src / f'{sid}_map.json').read_text())
        parts = list(m.values()) if 'symbols' not in m else [m]
        symbols = {}; functions = []
        for part in parts:
            for k, v in part['symbols'].items():
                if 'segment' in v: v = dict(segment=v['segment'], offset=v['offset'])
                elif v.get('kind') == 'import':
                    v = dict(module=v['module'], ordinal=v['ordinal'] if v['ordinal'] is not None else 'name:' + v['name'])
                else: continue
                if (sid, k) in MOVED:
                    was, now = MOVED[(sid, k)]
                    assert (v['segment'], v['offset']) == was, (sid, k)
                    v = dict(segment=now[0], offset=now[1])
                assert symbols.get(k, v) == v, (sid, k)
                symbols[k] = v
            for f in part['functions']:
                a = part['symbols'][f['symbol']]
                functions.append(dict(symbol=f['symbol'], segment=a['segment'], offset=a['offset'], size=f['size']))
        units = {u['function']: int(u['define'].split('=')[1]) for u in m.get('compilation_units', ())}
        (STAGE / f'{sid}_map.json').write_text(json.dumps(dict(symbols=symbols, functions=functions, units=units), indent=1))
    # one vocabulary for all shards: the types of gen/cybtank.h, the names of gen/names.py
    heads, log = canon.run(STAGE, wholedll.NE(DLL), lambda *a: import_name(imports, *a))
    return heads


class Project:
    src = STAGE
    dll = DLL
    out = HERE
    shards = [f'part{n:02}' for n in range(1, 8)]
    sdk_headers = {'gcomm.h', 'majorbbs.h', 'cybtank.h'}
    header_prototypes = True        # cybtank.h declares every function of the module
    # the two static variables of the registration check (part07, code segment 8): the map gives
    # the object's uninitialised data follows the 108-byte records (23:1296 here, 23:1404 in
    # TRM-CBTK); decoded[9] is first, found (4 bytes) follows
    extra_symbols = {'part07': {'found_record': ('int', 23, RECORDS * 108 + 9), 'decoded_activation': ('int', 23, RECORDS * 108)}}
    extra_functions = {}
    always_rename = ['usrnum']
    # the shared header reads the SDK headers with every `extern` object far ("imported data
    # occupy separate NE selectors"), and TSC_C set
    pre_include = ['#define TSC_C 1', '#define extern extern far']
    post_include = ['#undef extern']
    # back to the command line's options before each function, then the shard's own pragmas
    reset_pragmas = ['#pragma option -Od -O1 -Z-']
    reset_align = ['#pragma pack()']
    functions_unaligned = False
    # every further name a shard gives a kernel variable is an import name of its own (the
    # compiler then reads the variable again, as in the shard); Borland C++ 3.1 has no object of
    # no size, so further names of module data are casts of the address's one symbol
    alias_symbols = True
    alias_imports_only = True
    # Literals the shards still write in a function body, with the place the original keeps them
    # (the 16-bit operand of the original instruction that names each one; literals.py lists
    # them).  The original's data segments hold the literals of each function in function order,
    # between the strings the shards already name; a literal left to the compiler would be
    # collected at the start of the object's data instead.
    literals = {
        'update_province': {'0.25': (9, 0x0A17, 'float')},
        'tax_revenue': {'2.0': (9, 0x0AC4, 'float')},
        'zone_distance': {'2.0': (12, 0x0042, 'float')},
        'zone_bearing': {'2.0': (12, 0x0042, 'float'), '180.0': (12, 0x0046, 'float'), '3.1415926': (12, 0x004A, 'double')},
        'destroy_tank': {'0.05': (12, 0x0064, 'double'), '0.01': (12, 0x006C, 'double')},
        'victory_text': {'100.0': (12, 0x0109, 'float')},
        'cmd_who': {'""': (14, 0x0A49, 'char')},
        'damage_text': {'"light"': (14, 0x0C16, 'char'), '"moderate"': (14, 0x0C1C, 'char'), '"heavy"': (14, 0x0C25, 'char'),
                        '"severe"': (14, 0x0C2B, 'char'), '"critical"': (14, 0x0C32, 'char')},
        'heat_text': {'"cool"': (14, 0x0C3B, 'char'), '"normal"': (14, 0x0C40, 'char'), '"warm"': (14, 0x0C47, 'char'),
                        '"hot"': (14, 0x0C4C, 'char'), '"overheated"': (14, 0x0C50, 'char')},
    }
    # A floating constant is a double; the object that stands for it is a float.  Where that
    # changes the order of evaluation the operand is widened by hand.
    rewrites = {
        'update_province': [('(excess - excess * 0.25)', '((double)excess - excess * 0.25)')],
    }
    modifier_macros = True          # CT_FAR, CT_LOADDS, CT_STORAGE: expanded before parsing
    # original objects in link order: each code segment loads one data segment
    objects = [
        dict(name='G02', code=(2, 0, 9338), data=9, dname='D09'),
        dict(name='G03', code=(3, 0, 7679), data=10, dname='D10'),
        dict(name='G04', code=(4, 0, 6727), data=11, dname='D11'),
        dict(name='G05', code=(5, 0, 5288), data=12, dname='D12'),
        dict(name='G06', code=(6, 0, 7788), data=13, dname='D13'),
        dict(name='G07', code=(7, 0, 27785), data=14, dname='D14'),
        dict(name='G08', code=(8, 0, 405), data=23, dname='D23', library=True),
    ]

    def __init__(self):
        assert sha256(DLL.read_bytes()).hexdigest() == SHA
        self.imports = implib.read(WGLIB / 'GALIMP.LIB'); self.imports.update(implib.read(WGLIB / 'GSBLIMP.LIB'))
        heads = stage(self.imports)
        self.functions = []; self.symbol = {}; self.units = {}
        for sid in self.shards:
            m = json.loads((STAGE / f'{sid}_map.json').read_text())
            for f in m['functions']:
                self.functions.append((f['segment'], f['offset'], f['size'], sid))
                self.symbol[(f['segment'], f['offset'])] = f['symbol'].lstrip('_')
            for k, v in m['units'].items(): self.units[(sid, k.lstrip('_'))] = v
        self.functions.sort()
        (HERE / 'CYBTANK.H').write_bytes(canon.header(heads, self.owner).replace('\n', '\r\n').encode())
        self.header_text = '\n'.join(p.read_text(encoding='latin1') for d in (SDK, BCINC) for p in sorted(d.glob('*.[hH]')))
        self.header_words = set(re.findall(r'[A-Za-z_]\w*', self.header_text))
        self.sdk_typenames = set(re.findall(r'\b([A-Z][A-Z0-9_]{2,})\b', self.header_text)) | {'FILE', 'size_t'} | set(canon.TYPES.values())

    def include_dirs(self, sid):
        return [STAGE]

    def owner(self, seg, off):
        for s, o, n, sid in self.functions:
            if s == seg and o <= off < o + n: return sid
        return None

    def owned_name(self, addr, name):
        return self.symbol.get((addr[1], addr[2])) == name

    def in_object(self, obj, seg, off):
        c = obj['code']
        return c is not None and c[0] == seg and c[1] <= off < c[2]

    def defines(self, sid, obj):
        """The preprocessor settings each shard's verifier compiles it with for this object."""
        s = obj['code'][0]; B = {'__BORLANDC__': 1}
        if sid == 'part01': return [dict(B, PART01_SEGMENT=3 if s == 3 else 2)]
        if sid == 'part03': return [dict(B, PART03_SEGMENT=4 if s == 4 else 5)]
        if sid == 'part04':
            if s == 5: return [dict(B, PART04_SEG=5), dict(B, PART04_SEG=5, PART04_SWITCH_ONLY=1)]
            return [dict(B, PART04_SEG=6)]
        if sid == 'part07': return [dict(B, PART07_SEGMENT8=1)] if s == 8 else [dict(B)]
        return [dict(B)]

    def option_defines(self, sid, name):
        """part06 is verified one function at a time (-DCT06_ONLY=n): only the option pragmas
        that build sees apply to the function."""
        n = self.units.get((sid, name))
        return {'__BORLANDC__': 1, 'CT06_ONLY': n} if n else None

    def import_name(self, module, ordinal):
        return import_name(self.imports, module, ordinal)

    def data_name(self, seg, off):
        return names.DATA[seg][off][0]

    def data_decl(self, seg, off):
        return names.DATA[seg][off][1]

    # the data units see the same headers as the code
    data_includes = ['#define TSC_C 1', '#include "gcomm.h"', '#include "majorbbs.h"', '#include "cybtank.h"', '']
    known_types = set(canon.TYPES.values()) | {'struct module', 'struct btvblk'}

    def types(self):
        return canon.NEW

    def known_sdk(self, name):
        return name in self.header_words


def segopts(o):
    n = o['name']
    # one data segment per object, as the original's objects have: the uninitialised and
    # far-data segments carry the same name, so nothing is padded between them
    return (f'-zC{n}_TEXT -zR{n}_DATA -zTFAR_DATA -zS{n}_GRP -zD{n}_DATA -zG{n}_GRP -zBFAR_DATA\n'
            f'-zE{n}_DATA -zFFAR_DATA -zH{n}_GRP')


def exports():
    """EXPORTS lines from the original's entry and name tables (names are the linker's upper case)."""
    b = DLL.read_bytes(); h = struct.unpack_from('<I', b, 60)[0]
    u = lambda p: struct.unpack_from('<H', b, p)[0]

    def table(p):
        out = []
        while b[p]:
            s = b[p + 1:p + 1 + b[p]].decode('latin1'); p += 1 + b[p]; out.append((s, u(p))); p += 2
        return out
    res = table(h + u(h + 0x26)); non = table(struct.unpack_from('<I', b, h + 0x2c)[0])
    return res, non


def main():
    p = Project()
    for stale in list(HERE.glob('G[0-9][0-9].C')) + list(HERE.glob('D[0-9][0-9].C')): stale.unlink()
    g = wholedll.Generator(p)
    report = g.run()
    for r in report: print(r)
    print(f'{len(g.log)} notes in GENERATE.LOG')
    crlf = lambda s: s.replace('\n', '\r\n')
    res, non = exports()
    entries = g.ne.entries
    lines = [f'LIBRARY {res[0][0]}', 'PROTMODE', f"DESCRIPTION '{non[0][0]}'", 'EXPORTS']
    for table, resident in ((res[1:], True), (non[1:], False)):
        for name, ordinal in table:
            seg, off = entries[ordinal]
            fn = g.fn_name.get((seg, off))
            internal = f'={"_" + fn.upper()}' if fn and '_' + fn.upper() != name else ''
            lines.append(f'    {name}{internal}')
    (HERE / 'INFCT.DEF').write_bytes(crlf('\n'.join(lines) + '\n').encode())
    # import libraries for the two kernel DLLs under the module names the original records
    # (MAJORBBS, GALGSBL): IMPLIB from module definitions listing the SDK libraries' ordinals
    by_mod = {}
    for (mod, ordinal), name in sorted(p.imports.items()): by_mod.setdefault(mod, []).append((ordinal, name))
    implibs = []
    for mod, stem in (('MAJORBBS', 'GALIMP'), ('GALGSBL', 'GSBLIMP')):
        d = [f'LIBRARY {mod}', 'EXPORTS'] + [f'    {name} @{ordinal}' for ordinal, name in by_mod[mod]]
        # further import names for kernel variables a shard reads under several names
        for (m, ordinal), names in sorted(g.import_alias.items()):
            if m == mod: d += [f'    _{n.upper()} @{ordinal}' for n in sorted(names)]
        (HERE / f'{mod}.DEF').write_bytes(crlf('\n'.join(d) + '\n').encode())
        implibs.append((stem, mod))
    # the original's first code segment starts with 16 zero bytes in front of the start-up
    # code: an object linked ahead of c0phdll that puts one 16-byte array in _TEXT
    (HERE / 'PAD.C').write_bytes(crlf('/* PAD.C: the 16 zero bytes at 0001:0000, in front of the start-up code. */\n'
                                      'char pad[16] = { 0 };\n').encode())
    (HERE / 'PAD.CFG').write_bytes(crlf('-c -ml\n-zC_TEXT -zR_TEXT -zTCODE -zD_TEXT -zBCODE -zSPAD_GRP -zGPAD_GRP\n').encode())
    print(f'alias symbols: {sum(len(v) for v in g.alias_syms.values())} data, {sum(len(v) for v in g.import_alias.values())} import; '
          f'{len(g.odd_alias)} names at odd addresses share the plain symbol')
    bat = ['@echo off', 'b:\\bin\\bcc @PAD.CFG PAD.C > PAD.LOG']
    objs = []; libobjs = []
    for o in p.objects:
        (HERE / f'{o["name"]}.CFG').write_bytes(crlf(f'{FLAGS}\n{segopts(o)}\n-Ib:\\include -Is:\\\n').encode())
        bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["name"]}.C > {o["name"]}.LOG')
        bat.append(f'b:\\bin\\bcc @{o["name"]}.CFG {o["dname"]}.C > {o["dname"]}.LOG')
        (libobjs if o.get('library') else objs).extend([o['name'], o['dname']])
    bat += [f'b:\\bin\\implib {stem}.LIB {mod}.DEF > {stem}.LOG' for stem, mod in implibs]
    # the registration check (code segment 8, data segment 23) is linked from a library: its data
    # segment follows the far data of the run-time library modules, which only a library module does
    bat += ['if exist INFREG.LIB del INFREG.LIB', 'b:\\bin\\tlib INFREG.LIB ' + ' '.join('+' + n for n in libobjs) + ' > TLIB.LOG']
    bat += ['b:\\bin\\tlink @BUILD.LNK > LINK.LOG',
            'if errorlevel 1 goto failed', 'echo 0 > LINK.RC', 'goto done',
            ':failed', 'echo 1 > LINK.RC', ':done', 'exit']
    (HERE / 'RUN.BAT').write_bytes(crlf('\n'.join(bat) + '\n').encode())
    lnk = 'PAD p:\\c0phdll p:\\fpdmy +\n' + ' +\n'.join(objs) + '\nINFCT.DLL\nINFCT.MAP /m\n' \
          'p:\\phapi b:\\lib\\mathh INFREG GALIMP GSBLIMP p:\\bch286 /Twd /s /n\nINFCT.DEF\n'
    (HERE / 'BUILD.LNK').write_bytes(crlf(lnk).encode())


if __name__ == '__main__':
    main()
