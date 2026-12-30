# Handoff: names and types in the whole-DLL build (2026-12-22)

The generated sources of `INFCT.DLL` no longer hold placeholder names. The DLL is still
byte-identical to the vendor's.

| check | result |
|---|---|
| clean build (all generated files and `stage/` deleted, then `python3 build.py`) | exit 0, TLINK exit 0, 0 errors, 0 unresolved symbols |
| `cmp -s INFCT.DLL orig-uncracked/INFCT.DLL` | exit 0 |
| size, SHA-256 | 129,698 bytes, `b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3` |
| `python3 fdiff.py` | 0 of 162 functions differ |
| `python3 compare.py --functions` | 0 of 162 functions differ at their original address |
| inline assembly, `__emit__`, pseudo-registers | 0 |
| runs of raw hex bytes in `G*.C`, `D*.C`, `CYBTANK.H` | 0 |
| post-link patching | none: `INFCT.DLL` is what TLINK writes |
| files in `src/` and in `build/` outside this directory | unchanged (SHA-256 list before and after) |

## Before and after

Distinct identifiers in `G02..G08.C`, `D09..D14.C`, `D23.C` and `CYBTANK.H`, comments and strings left out.

| | before | after |
|---|---:|---:|
| `unk_*`, `bss_*`, `pad_*` | 0 | 0 |
| data objects named by address (`d09_06a7`) | 595 | 0 |
| functions named by address (`sub_07_31fb`) | 157 of 162 | 0 |
| placeholder members (`unknown_40`, `reserved5c`, `field_e0`, `property_46`) | 126 | 0 |
| members made up by the generator (`f0c`) | 24 | 0 |
| structures made up by the generator (`d09_004d_t`) | 2 | 0 |
| per-shard structures (`p05a_P05Tank`, `p06a_Ct06Vehicle`) | 186 | 0 |
| per-shard view types (`ct06_current__p06a`) | 1,018 | 0 |
| casts through those view types | 1,155 | 0 |
| pseudo-register uses (`_AX`) | 3 | 0 |
| lines, `G*.C` | 10,198 | 5,176 |
| lines, `D*.C` | 1,570 | 1,205 |
| lines, `CYBTANK.H` | none | 408 |

The `unk_*`/`bss_*`/`pad_*` patterns were already absent. The placeholders were the
address-made names in the rows below them.

## How it works

`G*.C`, `D*.C` and `CYBTANK.H` are generated: **edit the files in `gen/`, not the output.**

| file | holds |
|---|---|
| `gen/names.py` | the name of every function and data object by address, with its type; `TABLES` names the texts that only tables point at |
| `gen/cybtank.h` | the record layouts (`Tank`, `Session`, `Province`, `Account`, `WeaponType`, ...) with member offsets and size checks |
| `gen/canon.py` | rewrites the staged shard copies to those names and types; `EDITS`, `ARRAYS` and `TIDY` hold the hand-made changes |
| `CYBTANK.H` | output: `gen/cybtank.h` plus a prototype of each of the 162 functions |

`canon.py` finds the byte offset of each member access in the shard's own structure and writes
the member of the `cybtank.h` structure at that offset. An offset that does not resolve stops
the build. To rename something, change `gen/names.py` or `gen/cybtank.h`, run `python3 build.py`,
then `cmp`.

The number in the comment in front of each function and data object is its original address.

## Where the names come from

- The module's own text: the sysop DEBUG command prints field labels, and `INFCTMSG.MSG` has the option names and descriptions.
- The command table for the `cmd_*` functions, and the tables' own strings for `weapon_*`, `hull_*`, `topic_*` and so on.
- What the code does with a value. These names are inferences. A matching build proves the
  layout, sizes and types, not that the vendor used the same names.
- `cybertank-nt-decomp` has only address names, so it gave none.

Members called `unused` (six) are bytes that no function of the DLL names. In the bank flags of
a tank (`WeaponSlot.flags`) bit 2 is cleared but never tested, so it has no meaning on record.

## Left as it is

- `usrnum_volatile`: a second import name for `usrnum`, used twice in `cmd_send` (`G07.C`).
  The shard declares it `volatile`. It was there before, as a numbered alias.
- `#define usrnum sdk_usrnum` and the like at the top of each unit: the SDK headers make only the
  first variable of a list far, so the units declare these variables themselves.
- `D10.C` compiles with 8 "suspicious pointer conversion" warnings. They are new: the weapon
  table's handlers now have a prototype, and 8 entries hold a handler that takes no arguments.
- `D23.C` and `orig-uncracked/INFCT.DLL` hold the vendor's activation tables. Do not quote or commit them.

## Tier-3 cleanup and Paladine polish (2026-12-22)

This pass started with zero placeholder identifiers and 11 executable `goto`s. It ends with
zero placeholders and nine `goto`s, each explained with an adjacent `(sic)` comment. The two
jumps in `damage_tank` became calls followed by returns: BCC emits precisely the same bytes.
Equivalent rewrites of `fire_weapon`, `victory_text` and `cmd_build` changed machine code and
were rejected. Those nine shared branch targets preserve the original Borland jump layout.
`usrnum_volatile` now carries its own `(sic)` reload explanation.

All 162 functions have an author comment ending in `Original address: SS:OOOO.`. The generator
gets those addresses from the same function map used to name the functions. `gen/polish.py`
holds the documentation and the one accepted control-flow rewrite; `gen/wholedll.py` applies it
when writing each function. Both `gen/cybtank.h` and the generated header spell record offsets
as `+0xNN`; the audit independently checks all 141 annotated declaration offsets against the
parsed, packed record layout (a grouped declaration annotates its first member).

Verified-unused paths removed after checking the active build, generator and comparisons:

- `data_units/`, `alias_units/`, `alias_link/`, `link/`, `part04_5/`, `part04_55/`, `raw-bytes-backup/`
- `link_alias.py`, `link_probe.py`, `link_diagnostics.json`, `alias_link_diagnostics.json`, `alias_map.json`
- `prepare.raw-bytes-backup.py`, `gen/wholedll.raw-bytes-backup.py`

`orig-uncracked/` is retained. `polish-baseline.json` records the before counts and removal list.
No protected activation table contents were included in audit output.

The previous verification gap was that a byte-identical DLL alone did not check documentation,
field annotations, placeholder names or unexplained code-generation constructs. `audit_polish.py`
now checks those classes, all original function addresses, absence of inline assembly/raw byte
runs, the pruned paths and whole-DLL identity. `build.py` runs it after a successful link.
`python3 audit_polish.py --self-test` also runs six in-memory negative tests to ensure malformed
sources and annotations are rejected. These are presentation/build changes, with no runtime
behavior change or parity-harness/spec change outside this directory.

Final verification after deleting generated C/header/config files, objects, libraries, DLL/map
and all of `stage/`:

| Check | Result |
|---|---|
| `python3 build.py` | exit 0, TLINK exit 0, no errors/unresolved symbols; integrated audit PASS |
| `cmp -s INFCT.DLL orig-uncracked/INFCT.DLL` | exit 0 |
| `python3 fdiff.py` | 0/162 functions differ |
| `python3 compare.py --functions` | 0/162 functions differ at original addresses |
| `python3 audit_polish.py --self-test` | PASS, six rejection classes |
| Size | 129,698 bytes |
| SHA-256 | `b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3` |

Build and verification output is in `polish-clean-build.log` and `polish-verification.log`.
Only this whole-DLL directory was edited for this module. No commits or pushes were made.
