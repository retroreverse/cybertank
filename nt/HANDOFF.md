# Handoff: human-readable, byte-exact Cybertank NT C

Date: 2026-12-22.

## Verified result

A full `python3 -B build_exact.py --clean` completed with exit **0** after all
source and generator changes and removal of the obsolete backups. It deleted
and regenerated the local C/header inputs, objects, libraries, definitions, map
and DLL. An explicit `cmp -s` against the archived target returned **0**.

| Check | Before | After |
|---|---|---|
| Whole-DLL clean rebuild | exit 0 | exit 0 |
| Explicit `cmp -s` | exit 0 | exit 0 |
| Size | 81,920 bytes | 81,920 bytes |
| SHA-256 | `9e8bb889eff25d0145c86cdddf37835462fa11a5ff0c6b248671d7741f7ed002` | identical |
| Differing bytes, whole file and every PE section | 0 | 0 |

`humanization-verification.json` records the final result; `exact-result.json`
contains the per-section comparison. `humanization-build.log` contains the full
clean build output. `verify_alias_code.py` passed **160/160** module/report
function bodies, including fixups, call targets and linked addresses. The three
registration bodies are covered by the whole-DLL comparison.

## Names and presentation

The initial placeholder scan was taken before editing, and the baseline was
rebuilt from deleted generated sources/headers, OBJ, LIB, DEF, MAP and DLL files.
The final scan includes the three additional local header/report copies.

| Placeholder occurrences | Before | After |
|---|---:|---:|
| `sub_*` | 1,484 | 0 |
| `g_*` | 0 | 0 |
| `s_*` | 0 | 0 |
| `loc_*` | 0 | 0 |
| `arg1` / `arg2` | 0 | 0 |

There are also zero `CT_BUILD_sub_*` guards and zero unexplained legacy
`unknown*`/`reserved*` identifiers in the generated code. The final audit covers
17 active C/header inputs, including `U7.C`, which repeats `SEG7.C`.

- All **162** DOS `gen/names.py` function names match the NT vocabulary exactly.
  The NT-only function is `send_nation_report`.
- All function definitions carry a crisp comment ending with
  `Original address: 0xXXXXXXXX.` There are **341** such blocks across the
  generated/input views, including duplicated units and inactive guarded bodies.
- Every member in every locally declared structure/union carries its measured
  NT `+0xNN` offset: **2,204** annotations across those views.
- Compiler-dependent expression reuse, selector/declaration behavior and
  preserved diagnostic branches are marked `(sic)`.
- The repeat field pass corrected known meanings using the DOS `CYBTANK.H`
  vocabulary: `max_damage`, `new_heading`, `new_speed`, `prov_row`, `zone_row`,
  `cash`, `debt`, `population`, province resources/orders and catalog fields.
  It retained each shard's measured NT field types and partial layouts.

There are **35** unread offset-field declarations across the repeated views.
They retain `unk_0xNN` names using their actual NT offsets, rather than misleading
DOS offsets. They cover account/province/tank tails and unused catalog cells;
no expression directly reads or writes one. Known contents hidden by a sparse
SDK view instead have descriptive span names (`session_state`, `tank_header`,
`color_pointer_bytes`). No live field was renamed to an unexplained placeholder.

## Generator ownership

Do not hand-edit generated `SEG*.C`, `U*.C`, `XDATA.C`, `XBSS.C`, `REG.C`,
`NT_REPORT.C`, `common.h` or `nt.h`.

- `symbol_names.py`: original shard-member/data replacements, the shared
  function-name table, internal function aliases and function descriptions.
- `canonical_members.py`: type-aware member renaming, including local typedef
  aliases, arrays, pointer casts, nested member expressions and macro bodies.
  It uses `pycparser` only for types/coordinates; it never prints an AST as C.
- `humanize_sources.py`: literal-safe identifier replacement, function notes,
  compiler-quirk notes and measured structure/union offsets.
- `group_code.py`: original function selection/order and macro contexts, then
  naming/presentation before writing the C contribution.
- `make_exact_sources.py`: typed data/storage and the registration source.
- `build_exact.py`: complete regeneration, source audit, compilation and link.
  It copies the actual linked module objects to the verifier's `SEG*.OBJ` names.

Local copies of `common.h`, `nt.h` and `NT_REPORT.C` keep upstream `src/` fully
unchanged. The baseline records hashes of every upstream source file; the source
audit verifies those hashes. No reference DLL/archive or DOS file was modified.
The function vocabulary was copied into this build tree, so subsequent NT builds
do not depend on the DOS tree being present.

## Verification gaps closed

The source audit is mandatory in every build, before compilation. It rejects
function-name collisions at different addresses, placeholders (including stale
DOS registration prototypes), missing/misplaced function notes, incorrect or
missing member offsets, accesses to unexplained fields, inline assembly and raw
hex byte runs. It prints counts and identifiers only, never literal/table data.

Four regression tests cover literal preservation and renamed build guards;
type-specific member names through local aliases/casts/arrays and macro bodies;
NT alignment and nested union offsets; and rejection of live unexplained fields.
These close the macro-body and local-type-alias gaps found while humanizing.
The object verifier now resolves renamed functions and generated literal symbols
while retaining its original byte/fixup checks and five exact tail checks.

```sh
python3 -B build_exact.py --clean
python3 -B -m unittest -v test_humanization.py
PYTHONPATH=vendor:../.. python3 -B verify_alias_code.py
python3 -B verify_humanization.py
```

All four tests and both source/object verification commands passed after the
final clean rebuild. The build and verifier only read private activation data;
no activation/key table contents appear in this handoff or audit output.

## Compiler and link constraints retained

- BCC32 `-c -3 -Od -k-`, per-function selection and calibrated source pragmas;
  preserve expression spelling/reuse, signedness, import declarations and all
  NT `#pragma pack`/alignment choices.
- Original target function order and macro context, including ordered SEG4/SEG7
  bodies and the five calibrated bodies.
- The five 1/2/3/3/1-byte zero tails remain natural DWORD linker alignment.
- Genuine Borland startup/runtime objects; original object/library order;
  terrain data carried by the first module object and registration in `REG.LIB`.
- Original imported SDK `dfa*` names, import ordering, output name `infct.DLL`
  and export ordinals.
- Private build-local Wine prefixes (`wineprefix`, `faketime-prefix`) with
  `WINEDLLOVERRIDES=winemenubuilder.exe=d;winedbg.exe=d`. Every wineserver stop
  receives the appropriate explicit prefix. The private session clock supplies
  the archived PE timestamp `0x077324f8`; no post-link modification occurs.
- Zero inline assembly, `__emit__`, post-link patches or raw hex byte runs.

## Pruned artifacts

An explicit `grep -nE` check of all **14** active Python/shell/Makefile scripts
found **zero** references to these retired paths (`grep` exit 1). Only then were
they removed; `cleanup-result.json` records the checked scripts and paths:

- `superseded-diagnostic-link/`
- `make_exact_sources.raw-bytes-backup.py`
- `REG.raw-bytes-backup.C.txt`
- `U2.raw-bytes-backup.C.txt`
- `XBSS.raw-bytes-backup.C.txt`
- `XDATA.raw-bytes-backup.C.txt`

No git commits or pushes were made. All edits and deletions stayed inside this
`build/whole-dll` directory.
