"""Bring the staged shards to one vocabulary: the types of cybtank.h and the names of names.py.

Each shard was recovered on its own and lays the same records out in its own words, naming only
the members its functions touch (`unknown_40[6]`, `field_e0`, `property_46`, `prefix[0x3e]`).
Here every member access is resolved to its byte offset in the shard's own structure and written
as the member of the cybtank.h structure at that offset; the shards' structures, prototypes and
layout checks are then dropped.  Functions and variables are renamed by address.

Only the copies in stage/ are changed.  Nothing is guessed: an offset, size or name that does not
resolve is an error, and the linked DLL is compared with the original.
"""
import json, re
from pathlib import Path
import cdecl, names, typed_data
from cdecl import Decl
from csplit import split, tokens
from typed_data import TypeDB

HERE = Path(__file__).resolve().parent
HEADER = (HERE / 'cybtank.h').read_text()
MODWORDS = {'far', 'near', 'CT_STORAGE', '_loadds'}

# shard structure -> cybtank.h structure (or the SDK's own)
TYPES = dict(
    # common.h
    CtPosition='Tank', CtMap='Province', CtActor='Session', CtTerrain='Terrain', CtUser='Session',
    # part01
    CtAccount='Account', CtWeaponSlot='WeaponSlot', CtTankRecord='Tank', CtIncoming='IncomingMissile',
    CtOutgoing='OutgoingMissile', CtSession='Session', CtTankType='TankModel', CtGeneral='DemoRecord',
    CtWorld='Province', CtWeapon='WeaponType', CtSkill='FireControlType', CtCloak='SystemType', CtArmor='ArmorType',
    # part02 (its Armor is the chassis table, its Engine the armor table: the printed names say so)
    Hull='HullType', Armor='ChassisType', Engine='ArmorType', Weapon='WeaponType', Mount='WeaponSlot', Vehicle='Tank',
    Account='Account', Incoming='IncomingMissile', Sector='Province', Player='Session', Accessory='SystemType', Preset='TankModel',
    # part03
    P3Account='Account', P3Weapon='SystemSlot', P3Tank='Tank', P3User='Session', P3Armor='FireControlType',
    P3WeaponType='SystemType', P3Chassis='TankModel', P3Map='Province',
    # part04
    P4Map='Province', P4Equipment='WeaponSlot', P4Position='Tank', P4Shot='IncomingMissile', P4AreaShot='OutgoingMissile',
    P4Profile='Account', P4Actor='Session', P4Weapon='WeaponType', P4System='SystemType', P4Engine='ChassisType',
    P4Drive='FireControlType', P4Terrain='Terrain', P4Model='TankModel',
    # part05
    P05Equipment='WeaponSlot', P05Systems='SystemSlot', P05Tank='Tank', P05Account='Account', P05Map='Province',
    P05User='Session', P05Timing='SystemType', P05Command='Command', P05Help='HelpTopic', P05Session='struct user',
    P05Record='Province', P05WeaponType='WeaponType', P05TankClass='FireControlType',
    # part06
    Ct06Slot='WeaponSlot', Ct06Vehicle='Tank', Ct06Player='Session', Ct06VehicleType='ChassisType', Ct06Map='Province',
    Ct06Terrain='Terrain', Ct06Weapon='FireControlType', Ct06Armor='ArmorType', Ct06Chassis='HullType',
    Ct06Shield='TankModel', Ct06Gun='WeaponType', Ct06SystemType='SystemType',
    # part07
    CtStock='IncomingMissile', CtEquipment='SystemSlot', CtVehicle07='Tank', CtActor07='Session', CtStockType='WeaponType',
    CtMap07='Province', CtProfile07='Account', CtTerrain07='Terrain', CtEquipmentType='SystemType', CtDriveType='HullType',
    CtArmorType='ArmorType', CtFuelType='FireControlType', CtSession07='struct user', CtPasswordRecord='ActivationRecord',
)

# places that a rewrite of member names alone does not reach: {shard: [(old, new)]}, applied first
EDITS = {
    # (declared as one structure over the start of the system table)
    'part01': [('extern CtCloak far ct_cloak;', 'extern CtCloak far ct_cloak[];'), ('ct_cloak.name', 'ct_cloak[0].name'),
               # a byte of the spare space of the BBS's system record
               ('extern unsigned char far ct_sv[];', 'extern struct sysvbl far ct_sv;'),
               ('if (ct_sv[0x4ed] > 20)', 'if ((unsigned char)ct_sv.spare[31] > 20)'), ('++ct_sv[0x4ed]', '++ct_sv.spare[31]')],
    # (the shard wrote the compiler's register variable _AX; a variable of its own gives the same code)
    'part02': [('int chance;\n    setbtv', 'int chance, kind;\n    setbtv'),
               ('            /* Transient selector occupies AX on the exclusive branch paths. */\n            _AX=rand()%3+1;', '            kind=rand()%3+1;'),
               ('if(_AX==1)', 'if(kind==1)'), ('if(_AX==2)', 'if(kind==2)')],
    # the first two words of the map record
    'part03': [('short far *map; P3Tank far *tank;', 'P3Map far *map; P3Tank far *tank;'),
               ('typedef struct {char far *name; short power, range, unknown; long price; short extra;} P3Armor;',
                'typedef struct {char far *name; short w04, w06, w08, w0a; long price;} P3Armor;'),
               ('typedef struct {\n    char owner[30]; long score;', 'typedef struct {short x, y;} P3Map;\ntypedef struct {\n    char owner[30]; long score;'),
               ('p3_current->map[0]=', 'p3_current->map->x='), ('p3_current->map[1]=', 'p3_current->map->y=')],
    # row and column read as one long, for "%2d-%2d"
    'part05': [('extern char far * far p05_owner;', 'extern struct usracc far * far p05_owner;'), (' p05_owner,', ' p05_owner->userid,'), ('(p05_owner)', '(p05_owner->userid)'),
               ('long index;', 'int row, column;'), ('record.index,', 'record.row, record.column,')],
    # userid is the first member of the account record
    'part06': [('extern char far * far ct06_account;', 'extern struct usracc far * far ct06_account;'), (' ct06_account,', ' ct06_account->userid,'),
               ('#define margc ct06_argc\n', ''), ('#define margv ct06_argv\n', ''),
               ('#undef isalpha\n', '#include <ctype.h>\n'), ('#define isalpha(c) (ct06_ctype[(unsigned char)(c) + 1] & 12)\n', '')],
    'part07': [('extern char far * far ct_user_name;', 'extern struct usracc far * far ct_user_name;'), (' ct_user_name,', ' ct_user_name->userid,'), (' ct_user_name)', ' ct_user_name->userid)')],
}
# a second name of a kernel variable that keeps the compiler from reusing a value of the first
SECOND_NAMES = {'p05_channel'}
# two variables of a shard that are the elements of one array: {shard: [(array, first, second)]}
ARRAYS = {'part06': [('ct06_map_key', 'ct06_map_x', 'ct06_map_y')]}
# (shard, symbol): (address in its map, address of the record it lies in)
MOVED = {('part03', '_p3_armor'): ((11, 0x10A), (11, 0x108))}

SDK_TYPES = '''
struct user { int class; int *keys; int state; int substt; int lofstt; int usetmr; int minut4; int countr;
  int pfnacc; unsigned long flags; unsigned baud; int crdrat; int nazapc; int linlim; };
struct module { char descrp[25]; int (*lonrou)(); int (*sttrou)(); void (*stsrou)(); int (*injrou)(); int (*lofrou)();
  void (*huprou)(); void (*mcurou)(); void (*dlarou)(); void (*finrou)(); };
struct usracc { char userid[30]; };
struct sysvbl { char spare0[1230]; char spare[70]; };
struct btvblk { char b[1]; };
typedef struct { char b[1]; } FILE;
'''


def size_of(kind, pack=1):
    """Size of a byte-packed object; an array of no stated size counts as one element."""
    if kind[0] in ('int', 'flt', 'ptr'): return kind[2]
    if kind[0] == 'arr': return (kind[2] or 1) * size_of(kind[1])
    if kind[0] == 'struct': return layout(kind[1])[1]
    raise ValueError(f'no size for {kind[0]}')


def layout(st, pack=1):
    """([(offset, name, type)], size) of a byte-packed structure or union."""
    out = []; pos = end = 0
    for name, kind in st.members:
        n = size_of(kind); out.append((pos, name, kind)); end = max(end, pos + n)
        if not st.union: pos += n
    return out, end


class DB(TypeDB):
    def __init__(self):
        super().__init__(int_size=2, default_pack=1)

    def pointee(self, kind):
        return kind[1].typedef if kind[0] == 'struct' and kind[1].typedef else super().pointee(kind)

    def target(self, kind):
        """The structure a pointer points at."""
        name = (kind[1] or '').strip()
        if name in self.typedefs: return self.typedefs[name]
        if name.startswith('struct ') and name[7:] in self.structs: return ('struct', self.structs[name[7:]][-1])
        return None


def new_types(ne):
    names.add_table_names(ne)
    db = DB(); db.read(SDK_TYPES); db.read(HEADER.replace('ZONE_ROWS * ZONE_COLS', '450'))
    for seg, d in names.DATA.items():
        for off, (name, decl) in d.items(): db.read('extern ' + decl.replace('@', name) + ';')
    for name, decl in names.KERNEL.items(): db.read('extern ' + decl.replace('@', name) + ';')
    return db


NEW = None              # the types of cybtank.h and names.py (set by run)


def struct_of(new):
    return ('struct', NEW.structs[new[7:]][-1]) if new.startswith('struct ') else NEW.typedefs[new]


def data_name(seg, off):
    return names.DATA[seg][off][0]


def is_struct(k): return k is not None and k[0] == 'struct'


# what the shards spell out with a byte offset or a table, as the member or macro it stands for
TIDY = [
    (r'\(char far \*\)\s*([\w>.\[\]-]+->tank|[\w\[\]]+\.tank)\s*\+\s*0x20\b', r'\1->name'),
    (r'\(\(int far \*\)\(\(char far \*\)\s*(\w+->tank)\s*\+\s*0x104\)\)\[0\]', r'\1->systems[3].flags'),
    (r'\*\(\(char far \*\)\s*(\w+->province)\s*\+\s*63\)', r'\1->name[29]'),
    (r'\(char far \*\)\s*(\w+->province)\s*\+\s*34\b', r'\1->name'),
    (r'\(char far \*\)\s*(\w+->province)\s*\+\s*4\b', r'\1->owner'),
    (r'\(char far \*\)\s*(\w+\[\w+\]\.account)\b(?!->)', r'\1->userid'),
    # <ctype.h>
    (r'\bisalpha\((?=\*)', r'isalpha((unsigned char)'),
    (r'\((?:\(unsigned char\))?_ctype\[(\(unsigned char\)\*?margv\[\d\](?:\[0\])?) \+ 1\] & 12\)', r'isalpha(\1)'), (r'\b_ctype\[(\(unsigned char\)\*?margv\[\d\](?:\[0\])?) \+ 1\] & 12\b', r'isalpha(\1)'),
    (r'\((?:\(unsigned char\))?_ctype\[(\(unsigned char\)\*?margv\[\d\](?:\[0\])?) \+ 1\] & 2\)', r'isdigit(\1)'), (r'\b_ctype\[(\(unsigned char\)\*?margv\[\d\](?:\[0\])?) \+ 1\] & 2\b', r'isdigit(\1)'),
    (r'\bP3_USER_AT\b', 'SESSION_AT'),
]


class Rewriter:
    """Expressions of one shard, in the new vocabulary."""

    def __init__(self, sid, old, rename, new_kind, log):
        self.sid, self.old, self.rename, self.new_kind, self.log = sid, old, rename, new_kind, log
        self.errors = []

    def path(self, root, off, idx, want, first):
        """Text after the base expression that reaches offset `off` (plus the variable indexes)."""
        k = root; out = ''; idx = list(idx); sep = first
        while True:
            if is_struct(k):
                if off == 0 and not idx and is_struct(want): return out, k
                for o, name, m in layout(k[1], 1)[0]:
                    if o <= off < o + size_of(m, 1): break
                else: raise ValueError(f'{self.sid}: nothing at offset {off:#x} of {k[1].ref}')
                out += sep + name; sep = '.'; off -= o; k = m; continue
            if k[0] == 'arr':
                es = size_of(k[1], 1)
                if idx:
                    if idx[0][0] == es: n, e = idx.pop(0); part = e
                    elif len(idx) == 2 and idx[1][0] == es:      # [row][column] of a flat table
                        w = idx[0][0] // es; part = f'{self.group(idx[0][1])} * {w} + {self.group(idx[1][1])}'; idx = []
                    else: raise ValueError(f'{self.sid}: index step {idx[0][0]} in elements of {es}')
                    c = off // es; off -= c * es
                    out += f'[{part}]' if not c else f'[{part} + {c}]'; sep = '.'; k = k[1]; continue
                if off == 0 and want[0] == 'arr': return out, k
                c = off // es; off -= c * es; out += f'[{c}]'; sep = '.'; k = k[1]; continue
            if off or idx: raise ValueError(f'{self.sid}: {off:#x} bytes into a {k}')
            if want[0] in ('int', 'ptr', 'flt') and size_of(want, 1) != size_of(k, 1):
                raise ValueError(f'{self.sid}: {want} is {k} in cybtank.h ({out})')
            return out, k

    @staticmethod
    def group(e):
        e = e.strip()
        return e if re.fullmatch(r'[\w.>\-]+|\(.*\)', e) and not re.search(r'(?<!-)>|-(?!>)', e) else f'({e})'

    def expr(self, text, env, locals_=frozenset()):
        toks = [(k, text[a:b]) for k, a, b in tokens(text)]
        return self.span(toks, env, locals_)

    def span(self, toks, env, locals_):
        out = []; i = 0; n = len(toks); prev = ''
        sig = lambda j: next((x for x in range(j, n) if toks[x][0] not in ('ws', 'comment')), n)
        while i < n:
            k, t = toks[i]
            if k in ('ws', 'comment'): out.append(t); i += 1; continue
            if k != 'word': out.append(t); prev = prev[-1:] + t; i += 1; continue
            if prev in ('->',) or prev.endswith('.') and prev[:1] != '.':
                self.log.append((self.sid, 'member kept', t)); out.append(t); prev = 'w'; i += 1; continue
            if t in TYPES and t not in locals_:
                # a declaration of locals or a parameter puts names into the environment
                i2 = self.declare(toks, i, env)
                out.append(TYPES[t]); prev = 'w'; i += 1; continue
            if t == 'struct' and sig(i + 1) < n and toks[sig(i + 1)][1] in TYPES:
                i = sig(i + 1); self.declare(toks, i, env); out.append(TYPES[toks[i][1]]); prev = 'w'; i += 1; continue
            if t in env and env[t] is not None:
                old, new = env[t]; name = t if t in locals_ else self.rename.get(t, t)
                text = name; off = 0; idx = []; k0 = old; root = new; first = '.'; moved = False
                j = i + 1; end = i + 1
                while True:
                    j = sig(j)
                    if j >= n: break
                    c = toks[j][1]
                    if c == '[' and k0[0] in ('arr', 'ptr') and not (k0[0] == 'ptr' and k0[3]):
                        d = 0; e = j
                        while True:
                            d += toks[e][1] == '['; d -= toks[e][1] == ']'
                            if d == 0: break
                            e += 1
                        inner = self.span(toks[j + 1:e], env, locals_).strip()
                        if k0[0] == 'arr':
                            es = size_of(k0[1], 1); k0 = k0[1]
                            if re.fullmatch(r'\d+', inner): off += int(inner) * es
                            else: idx.append((es, inner))
                        else:
                            if moved or off or idx: more, root = self.path(root, off, idx, k0, first); text += more
                            text += f'[{inner}]'; k0, root = self.old.target(k0), NEW.target(root)
                            if k0 is None or root is None: j = e + 1; end = j; k0 = None; break
                            off = 0; idx = []; first = '.'; moved = False
                        moved = moved or bool(idx) or bool(off) or k0 is not None and root[0] == 'arr'
                        j = e + 1; end = j; continue
                    if c == '.' and is_struct(k0): j = sig(j + 1)
                    elif c == '-' and toks[j + 1][1] == '>' and k0[0] == 'ptr':
                        target = self.old.target(k0)
                        if target is None: break
                        if moved: more, root = self.path(root, off, idx, k0, first); text += more
                        k0 = target; root = NEW.target(root); off = 0; idx = []; first = '->'; j = sig(j + 2)
                        if root is None: raise ValueError(f'{self.sid}: {text} points at nothing known')
                    else: break
                    m = toks[j][1]
                    for o, name_, kind in layout(k0[1], 1)[0]:
                        if name_ == m: break
                    else: raise ValueError(f'{self.sid}: {text} has no member {m}')
                    off += o; k0 = kind; moved = True; j += 1; end = j
                if k0 is not None and moved:
                    try: more, _ = self.path(root, off, idx, k0, first)
                    except ValueError as e:
                        self.errors.append(f'{e}: {"".join(x[1] for x in toks[i:end])}'); more = '.UNRESOLVED'
                    text += more
                out.append(text); prev = 'w'; i = end; continue
            out.append(t if t in locals_ else self.rename.get(t, t)); prev = 'w'; i += 1
        return ''.join(out)

    def declare(self, toks, i, env):
        base = toks[i][1]
        old = self.old.typedefs.get(base) or ('struct', self.old.structs[base][-1]); new = struct_of(TYPES[base])
        words = [x for x in toks[i + 1:i + 60] if x[0] not in ('ws', 'comment')]
        j = 0
        while True:
            stars = 0
            while j < len(words) and (words[j][1] in MODWORDS or words[j][1] == '*'): stars += words[j][1] == '*'; j += 1
            if j >= len(words) or words[j][0] != 'word': return
            name = words[j][1]; j += 1
            if stars: env[name] = (('ptr', base if base in self.old.typedefs else 'struct ' + base, 4, False), ('ptr', TYPES[base], 4, False))
            else: env[name] = (old, new)
            if j < len(words) and words[j][1] == ',' and (j + 1 < len(words)) and (words[j + 1][1] == '*' or words[j + 1][1] in MODWORDS): j += 1; continue
            return


def fields_db(text):
    db = DB(); db.read(text.replace('CT_STORAGE', ''))
    return db


def run(stage, ne, import_name):
    global NEW
    NEW = new_types(ne)
    log = []; heads = {}; errors = []
    common_old = (stage / 'common.h').read_text(encoding='latin1')
    every = {n for d in names.FUNCTIONS.values() for n in d.values()} | {v[0] for d in names.DATA.values() for v in d.values()}
    kernel = {}                 # kernel symbols any shard has in its map
    for path in stage.glob('part??_map.json'):
        for k, v in json.loads(path.read_text())['symbols'].items():
            if 'module' in v: assert kernel.setdefault(k, v) == v, k
    symname = lambda k: k[1:] if k.startswith('_') else k
    imports = {symname(k): import_name(v['module'], v['ordinal']) if v['module'] in ('MAJORBBS', 'GALGSBL') else symname(k)
               for k, v in kernel.items() if re.fullmatch(r'\w+', k)}
    for path in sorted(stage.glob('part??.c')):
        sid = path.stem; text = path.read_text(encoding='latin1')
        for a, b in EDITS.get(sid, ()):
            assert a in text, (sid, a); text = text.replace(a, b)
        text = re.sub(r'\(CtActor (?:far|CT_FAR) \*\)\s*', '', text)
        m = json.loads((stage / f'{sid}_map.json').read_text())
        for (s, k), (was, now) in MOVED.items():
            if s == sid:
                v = m['symbols'][k]; assert (v['segment'], v['offset']) == was; m['symbols'][k] = dict(segment=now[0], offset=now[1])
        for array, first, second in ARRAYS.get(sid, ()):
            at, more = m['symbols'].pop('_' + first), m['symbols'].pop('_' + second)
            assert (more['segment'], more['offset']) == (at['segment'], at['offset'] + 2)
            m['symbols']['_' + array] = at
            text, n = re.subn(rf'(extern [^;]*\b){first}, {second};', rf'\1{array}[2];', text); assert n == 1
            text = re.sub(rf'&\s*{first}\b', array, text)
            text = re.sub(rf'\b{first}\b', array + '[0]', text); text = re.sub(rf'\b{second}\b', array + '[1]', text)
        # the shared header's declarations belong to every shard (the generator drops unused ones)
        body = re.search(r'(?s)#pragma pack\(1\).*(?=\n#endif)', common_old).group(0)
        body = re.sub(r'(?m)^#(if|endif|else).*$', '', body)
        text = text.replace('#include "common.h"\n', body + '\n', 1)
        text = re.sub(r'\bCT_FAR\b', 'far', re.sub(r'\bCT_LOADDS\b', '_loadds', text))
        shared = {n for n in re.findall(r'(?m)^extern[^;]*?(\w+)(?:\[\w*\])?;', body) if len(re.findall(rf'\b{n}\b', text)) > 0}
        old = fields_db(text)
        addr = {k.lstrip('_'): (v['segment'], v['offset']) for k, v in m['symbols'].items() if 'segment' in v}
        # names declared by the shared header only
        for k, a in {'ct_terrain': (9, 0), 'ct_target_y': (9, 0x659), 'ct_target_x': (9, 0x65b), 'ct_target_enabled': (9, 0x65d),
                     'ct_users': (9, 0x6ab), 'ct_condition': (7, 0x239a), 'ct_terrain_property': (5, 0xa1f), 'ct_at_target': (5, 0xa74),
                     'ct_flush_all': (5, 0x34), 'ct_flush_others': (5, 0x75)}.items(): addr.setdefault(k, a)
        if sid == 'part07': addr.update(found=(23, 0x519), decoded=(23, 0x510))
        rename = {k: v for k, v in imports.items() if k != v and k not in SECOND_NAMES}; taken = {}; doubled = set()
        for k, (seg, off) in sorted(addr.items(), key=lambda x: (x[1], x[0].startswith('local_'))):
            if seg in names.FUNCTIONS: rename[k] = names.FUNCTIONS[seg][off]
            elif seg in names.DATA:
                new = data_name(seg, off)
                if new in taken: log.append((sid, 'two names', f'{k}, {taken[new]}: {new}'))
                if new in taken: doubled |= {k, taken[new]}
                rename[k] = new; taken.setdefault(new, k)
        declared = set()
        rw = Rewriter(sid, old, rename, None, log)
        genv = {}
        for k, kinds in old.decls.items():
            if k in addr and addr[k][0] in names.DATA:
                genv[k] = (kinds[0], NEW.decls[data_name(*addr[k])][0])
            elif imports.get(k) in NEW.decls: genv[k] = (kinds[0], NEW.decls[imports[k]][0])
            else:
                base = kinds[0]
                while base[0] == 'arr': base = base[1]
                t = old.target(base) if base[0] == 'ptr' else base
                if is_struct(t):
                    ref = (base[1] or '').replace('struct ', '') if base[0] == 'ptr' else t[1].ref
                    if ref in TYPES: genv[k] = (kinds[0], ('ptr', TYPES[ref], 4, False))
        out = []
        for it in split(text):
            kind, src = it[0], it[1]
            if kind == 'ws': out.append(src); continue
            if kind == 'pp':
                out.append(rw.expr(' ' + src[1:], dict(genv)).replace(' ', '#', 1) if re.match(r'#\s*define', src) else src); continue
            if kind == 'func':
                head = it[3]; types = set(TYPES) | {'FILE'}
                strip = lambda s: re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
                loc = cdecl.function_locals(strip(head), src[len(head):], types)
                clash = loc & (every | {rename[k] for k in re.findall(r'\w+', src) if k in rename})
                if clash: raise ValueError(f'{sid} {it[2]}: locals {sorted(clash)} hide names of the module')
                env = {k: v for k, v in genv.items() if k not in loc}
                new = rw.expr(src, env, loc)
                out.append(new); name = rename.get(it[2])
                if name: heads.setdefault(addr[it[2]], {})[sid] = re.sub(r'\s+', ' ', strip(new[:new.index('{')])).strip()
                continue
            # (CT_STORAGE, near or far by segment, is parsed as the modifier no shard uses)
            clean = re.sub(r'/\*.*?\*/', ' ', src, flags=re.S).replace('CT_STORAGE', 'huge')
            d = Decl(clean)
            if 'typedef' in d.storage:
                for dd in d.decls:
                    if dd['name'] not in TYPES and '? 1 : -1' not in clean: raise ValueError(f'{sid}: typedef {dd["name"]} has no counterpart')
                continue
            for dd in d.decls:
                k = dd['name']
                if k in addr and addr[k][0] in names.FUNCTIONS: continue            # prototypes: cybtank.h
                if k in addr and addr[k][0] in names.DATA:
                    mod = [w for w in re.findall(r'\w+', clean[dd['a']:dd['na']]) if w in ('far', 'near', 'huge')]
                    before = clean[dd['a']:dd['na']].rstrip()
                    where = {'huge': 'CT_STORAGE ', 'far': 'far ', 'near': ''}[mod[-1]] if mod and before.endswith(mod[-1]) else ''
                    decl = names.DATA[addr[k][0]][addr[k][1]][1]
                    if rename[k] in declared or k in shared and k in doubled: continue
                    declared.add(rename[k])
                    out.append('extern ' + decl.replace('@', where + rename.get(k, k)) + ';\n'); continue
                if k not in imports and not dd['isfunc']: continue                   # the segments as byte arrays
                new = rename.get(k, k)
                if k in imports and dd['isfunc']: continue                           # the SDK headers declare it
                if new in names.KERNEL and k not in SECOND_NAMES:
                    if new in declared: continue
                    declared.add(new)
                    out.append('extern ' + names.KERNEL[new].replace('@', 'far ' + new) + ';\n'); continue
                one = d.single(dd)
                for t, new in TYPES.items(): one = re.sub(rf'\b{t}\b', new, one)
                out.append(one.replace('huge', 'CT_STORAGE') + '\n')
        errors += rw.errors
        text = re.sub(r'(?m)^#pragma pack\(1?\)\n', '', ''.join(out))
        for a, b in TIDY: text = re.sub(a, b, text)
        text = text.replace('extern volatile int far usrnum_volatile;', 'extern volatile int far usrnum_volatile; /* (sic) Reload the imported user number at each use. */')
        text = re.sub(r'\n{3,}', '\n\n', text)
        path.write_text('#include <stddef.h>\n#include "gcomm.h"\n#include "majorbbs.h"\n#include "cybtank.h"\n' + text, encoding='latin1')
        # (names of the shared header are in the map of every shard)
        sym = {'_' + rename[k]: dict(segment=a[0], offset=a[1]) for k, a in addr.items() if k in rename}
        for k, v in kernel.items():
            new = rename.get(symname(k), symname(k))
            if re.search(rf'\b{re.escape(new)}\b', text): sym['_' + new] = v
        m['symbols'] = sym
        for f in m['functions']: f['symbol'] = '_' + rename[f['symbol'].lstrip('_')]
        m['units'] = {'_' + rename[k.lstrip('_')]: v for k, v in m['units'].items()}
        (stage / f'{sid}_map.json').write_text(json.dumps(m, indent=1))
    if errors: raise ValueError('members that do not resolve:\n' + '\n'.join(sorted(set(errors))))
    (stage / 'common.h').unlink()
    return heads, log


def header(heads, owner):
    """cybtank.h with the prototype of every function, from its definition in the owning shard."""
    seg_of = {2: 'G02', 3: 'G03', 4: 'G04', 5: 'G05', 6: 'G06', 7: 'G07', 8: 'G08'}; L = []; last = None
    for (seg, off), by in sorted(heads.items()):
        if seg != last: L.append(f'\n/* ---- {seg_of[seg]}.C ---- */'); last = seg
        L.append(by[owner(seg, off)] + ';')
    text = HEADER.replace('/* @PROTOTYPES@ */\n', '\n'.join(L).lstrip('\n') + '\n')
    assert '@' not in text
    return text
