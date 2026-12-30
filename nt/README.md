# Cybertank NT whole-DLL source link

The six generated C translation units reproduce all 159 corresponded user
functions in target order. `NT_REPORT.OBJ` supplies the 160th function. The
grouped OMF check proves all 160 complete emitted bodies, fixups, and internal
calls against the archived `INFCT.DLL`. Five target-only zero tails (1, 2, 3,
3, 1 bytes) are exactly the DWORD alignment between link contributions. The
original per-function verifier was not changed.

Run from this directory:

```sh
python3 -B build_exact.py --clean
python3 -B -m unittest -v test_humanization.py
PYTHONPATH=vendor:../.. python3 -B verify_alias_code.py
```

`build_exact.py` regenerates every local C/header before compiling; `--clean`
deletes generated sources, headers, objects, libraries and link outputs first.
It also audits names, function notes, member offsets and source-only constraints.
The member-name pass uses `pycparser` for source coordinates and type resolution;
it never emits C through an AST printer.

`VALIDATE.C` is the recovered registration lookup, decoder and comparison;
`make_exact_sources.py` copies its functions into `REG.C`.
The 106 same-address module-data aliases are redirected in generated C
expressions to their canonical allocation; the 60 internal code aliases and
19 imported-data aliases are resolved. `verify_alias_code.py` checks all 160
function bodies and the five link alignment tails, and their addresses in the
linked `infct.DLL` and `infct.MAP`.

The unreferenced diagnostic link and raw-byte backup files have been removed.
`cleanup-result.json` records the reference check and the six removed paths.

## Byte-exact link

`build_exact.py` produces `infct.DLL`, which is byte-identical to the archived
`INFCT.DLL` (SHA-256
`9e8bb889eff25d0145c86cdddf37835462fa11a5ff0c6b248671d7741f7ed002`, 81,920
bytes, zero differing bytes in the PE header and in every section). Run it
from this directory:

```sh
python3 -B build_exact.py --clean
```

It uses only C sources with BCC32, TLIB, IMPLIB and TLINK32 under headless
Wine, plus `libfaketime` on the private Wine session clock for the PE time.
There is no assembly and nothing is patched after the link.

What the exact link changes relative to the diagnostic link:

- **Object order.** `C0D32.OBJ` is first, so its 0xc7 bytes of startup data
  open `DATA`. TLINK32 gives a zero-length contribution that follows an
  unaligned end a four-byte slot. The order `M2, XDATA, NT_REPORT, M3, XBSS,
  M4, M5, M6, M7` keeps every data-only object behind an aligned end in each
  segment. `M2` (`U2.C`: `SEG2.C` plus the terrain table at `DATA+0xc8`)
  carries both code and data directly after the startup object.
- **Module data.** `XDATA.C` holds `DATA+0x138..0x29a8` and the leading
  module BSS; `XBSS.C` holds the trailing module BSS. The last BSS object
  ends at `0x3d46` (`ct06_map_y` is a `short`), and the same linker slot rule
  places the runtime BSS at `0x3d4c` as in the target.
- **String literals.** `U7.C` is `SEG7.C` with its 11 literals naming their
  recovered storage in the module data, so the code references the target
  addresses and the object adds no second copy.
- **Registration module.** `REG.C` is one translation unit (table, strings,
  three functions, BSS in target order) archived into `REG.LIB` with TLIB and
  listed after the import libraries. The linker then places its code, data
  and BSS after the Borland runtime modules, as in the target.
- **Imports.** The module units are compiled with the SDK's `dfa*` names for
  the ten record calls, so the objects reference the imported names directly.
  `WGSX.DEF`, `GALX.DEF` and `GALMEX.DEF` list the target's import names in
  alphabetical order without aliases; IMPLIB builds the import libraries.
  With these the linker emits the target's import order.
- **Output name.** The link writes `infct.DLL`; TLINK32 copies that file name
  into the export directory.

`verify_exact.py` compares `infct.DLL` with the archived DLL and writes
`exact-result.json`.

## Typed data

`make_exact_sources.py` writes the data of `U2.C`, `XDATA.C`, `XBSS.C` and
`REG.C` as typed C through `typed_data.py`:

- text is a string literal, one definition per string (`char ct_title[] =
  "...";`; strings without a symbol are named from their text, `str_gauss_rifle`);
- a table the sources declare uses that structure, chosen among the names of
  the address for the one that names most members (`P4Weapon ct_weapons[16]`,
  `P05Command p05_commands[52]`, `P4Terrain ct_terrain[7]` in `U2.C`); tables
  no shard describes whole are declared in `symbol_names.py`;
  structures are laid out under `-a4` as in `src/`;
- relocated cells name their target string or function (`cmd_help`);
- a table with pointers and no fitting declaration is a structure of its
  cells and words (`struct ct_module_t`, which `symbol_names.py` turns into the SDK's `struct module`);
- module BSS carries declared types (`struct btvblk *ct_accounts;`).

`REG.C` writes each of the 20 lookup matrices as `char matrix[10][10]`, ten rows
of ten characters without terminators; its module names and descriptions are
string literals that the rows name.
`DATA-TYPES.LOG` lists the declarations that did not fit an object.
The obsolete raw-byte generator and its saved outputs have been removed.

## Symbol names

`symbol_names.py` owns the shared DOS/NT function vocabulary and the original
shard-member/data replacements. `canonical_members.py` applies the DOS
`CYBTANK.H` field vocabulary to typed declarations and expressions, including
local aliases, pointer casts and macro bodies. `humanize_sources.py` supplies
function notes, NT member offsets and `(sic)` annotations for compiler quirks.
Only identifiers and comments change; expressions, storage, packing and the
calibrated compiler pragmas retain their original spelling.

The NT build carries its own tables, so it does not depend on the DOS build
tree. Local `common.h`, `nt.h` and `NT_REPORT.C` are regenerated copies of the
upstream inputs; upstream `src/` stays untouched. Edit generators, then run a
clean build. `HANDOFF.md` records the baseline, counts and verification results.
