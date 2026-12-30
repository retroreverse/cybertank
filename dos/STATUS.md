# INFCT whole-DLL status: byte-exact against the vendor DLL (2026-12-19)

`python3 build.py` (this directory) builds `INFCT.DLL` from generated C with Borland
C++ 3.1 (`bcc`, `implib`, `tlib`, `tlink /Twd /s /n @BUILD.LNK`) in headless DOSBox.
The result is **byte-identical** to the vendor's uncracked `INFCT.DLL`.

| | |
|---|---|
| target `orig-uncracked/INFCT.DLL` | 129698 bytes, dated 1994-10-15, sha256 `b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3` |
| candidate `INFCT.DLL` | 129698 bytes, sha256 `b8b6622185c1edfe6e76adb4a8e6e2e4baee0c89b35dfb95b53775c9e939bbf3` |
| `cmp` | no output, exit 0 (0 bytes differ) |
| `compare.py --functions` | header and NE tables 0 differing; 25/25 segments raw-diff 0, relocation sets equal; 0 of 162 functions differ |
| `fdiff.py` | 0 of 162 functions differ in size or bytes |

The target comes from `ISVJAB/infct.zip`
(`/home/retroreverse/Claude/ibw/bbs/mirror/nas/BBS/gwart/gwart/ISVJAB/infct.zip`); the copy
in `orig-uncracked/` is read-only and `prepare.py` checks its SHA-256 before generating.
No inline assembly, `__emit__`, TASM or post-link patching is used. `src/` and the
function-level verifiers are unchanged.

## Typed data units

`D09.C`..`D14.C` and `D23.C` are written as typed C (`gen/typed_data.py`, called from
`emit_data_tu` in `gen/wholedll.py`); the DLL is unchanged, byte for byte.

- Names and types come from `gen/names.py` and `gen/cybtank.h` (since 2026-12-22; see
  `HANDOFF.md`). The comment in front of an object is its original offset.
- Text is a string literal, one definition per named offset.
- Tables have the record types of `CYBTANK.H` (`Command commands[52]`, `Terrain terrain_types[7]`)
  or of the SDK (`struct module infct_module`). Pointers name their targets.
- Zero storage is `= {0}`.
- Segment 23 is `ActivationRecord activation_records[12]`: two pointers and `char matrix[10][10]`
  (since 2026-12-22; `opaque_data` is gone). The staged `part07.c` reads
  `record->matrix[row][digit]`. Do not quote or commit the vendor's rows.
- Data segment 11 has `SystemType system_types[5]` at 0158 and `TankModel tank_models[14]` at 01B2. The shards name
  these tables from inside a record (`p3_weapon_types` at 015C, `presets` at 01B0); `RETARGET` and
  `MOVED` in `prepare.py` move both names to the start of the record in the staged copies. That
  leaves no undeclared bytes at 01B0: they are the high word of the last price, 95000.

Before this, every non-pointer object was an `unsigned char` array of hex bytes. The
pre-change generator is `gen/wholedll.raw-bytes-backup.py` (and `prepare.raw-bytes-backup.py`);
the pre-change units are in `raw-bytes-backup/`.

## What differs from the TRM-CBTK copy

The shards in `src/` were verified against the TRM-CBTK `INFCT.DLL`
(sha256 `da344568e0c47006e52cc981c458a3d13be4b01aeb3d720440636809d44e0801`). The two
files differ in 1752 bytes, all from one fact: the registration table has **12** records
in the vendor DLL and **13** in TRM-CBTK.

| where | vendor | TRM-CBTK |
|---|---|---|
| segment table, file 0x182 and 0x186 (segment 23 length, minimum allocation) | 0x066C (1644) | 0x06EB (1771) |
| segment 8, 8 bytes (file 0x1A60A..0x1A6AE) | record count 12; `decoded` at 23:0510, `found` at 23:0519 | record count 13; `decoded` at 23:057C, `found` at 23:0585 |
| segment 23 | 12 records of 108 bytes with their digit tables, 24 relocations | 13 records, every digit table zero, 26 relocations, 24 link words `0000` |

`prepare.py` handles this in the staged copy of `part07.c` only (`RETARGET`: the two
`13`s of `password_records[13]` and the `sub_08_00b4(..., 13)` call become `RECORDS` = 12)
and places `decoded`/`found` at `RECORDS * 108`. `D23.C` is generated from the vendor
DLL's segment 23 like every other data unit. `D23.C` and `orig-uncracked/INFCT.DLL` hold
the vendor's registration tables; do not quote them.

The 48-byte residue described below does not occur with this target: every pointer
link word in the vendor's segment 23 is `FFFF`, which is what TLINK writes.

Also changed: `compare.py --functions` read `shards.json` in a shape it no longer has;
it now takes the function table from `FUNCTIONS.JSON`.

The section below is the earlier status against TRM-CBTK, kept for reference. Its
"not from the verified shards" list (`PAD.OBJ`, `bch286`, `INFREG.LIB`, `literals`,
`rewrites`, staging) still applies to the current build.

---

# INFCT whole-DLL status against TRM-CBTK: multi-segment recipe (2026-12-19, superseded)

`python3 build.py` (this directory) generates one code unit per original object
(`G02.C`..`G08.C`) and one data unit per data segment (`D09.C`..`D14.C`, `D23.C`),
compiles them with Borland C++ 3.1 in headless DOSBox and links with
`tlink /Twd /s /n @BUILD.LNK`. TLINK exits 0 with 0 unresolved symbols.

| | |
|---|---|
| target `INFCT.DLL` | 129698 bytes, sha256 `da344568e0c47006e52cc981c458a3d13be4b01aeb3d720440636809d44e0801` |
| candidate | 129698 bytes, sha256 `d8fa0adc534f38ff64b6254d52ab5316cd92e6371af565f63cb3eb4b4ba763d5` |
| `cmp -l` | **48 bytes differ**, all in segment 23 (file 0x1F26C..0x1F715) |
| everything else | header, NE tables, 25/25 segments, all relocation tables, 162/162 functions: equal |

**Not byte-exact.** The 48 bytes are the link words of 24 far-pointer relocation
sites in the registration table (23:006C..0515, two per record for records 1..12).
TLINK ends every non-additive chain with `FFFF`; the target holds `0000` there.
In the target, 23:0008..05F4 is one unbroken run of zeros that covers those link
words and every digit table, while the two sites of record 0 (23:0000, 23:0004)
and the other 2308 chains of the file end in `FFFF`. That is what a zero fill of
the table after the link leaves behind, and the archive this DLL comes from is a
cracked release. No C source or TLINK input was found that writes `0000` there
(BCC emits plain `LEDATA`, no `LIDATA` or overlapping records), and patching the
linked file is outside the rules, so the difference stays.

Not from the verified shards, all in `prepare.py`:

- `PAD.OBJ`: 16 zero bytes in `_TEXT` ahead of `c0phdll` (the target has them; their origin is unknown).
- `bch286` in the library list (gives the target's 0x9A-byte `_DATA` with `__stklen`).
- `G08`+`D23` go through Borland `TLIB` into `INFREG.LIB`, because the target places segment 23 after the `mathh` far data, which only a library module does.
- `literals`: 20 string and floating literals in 9 functions are named objects at their original addresses instead of compiler-emitted literals.
- `rewrites`: in `update_province` (2:1A03), `(excess - excess * 0.25)` is written `((double)excess - excess * 0.25)` so the order of evaluation survives the constant becoming a `float` object.
- staging (`stage/`): the shards with the SDK-hiding `#define`/`#undef` lines removed; the generator hides SDK names itself.

Check: `python3 compare.py` (per-segment table), `python3 fdiff.py` (per function),
`python3 idiff.py NAME` (instructions; needs capstone on `PYTHONPATH`).

The sections below describe the earlier single-pass alias link (`link_alias.py`,
18 segments) and are kept for reference.

---

# INFCT whole-DLL link status (2026-12-19)

The Borland `TLINK` stage now exits **0** with **0 unresolved symbols**. This is
an intermediate source-only reconstruction, not a byte-exact DLL. The original
DLL, `src/part07.c`, and the passing 162/162 function verifier were not edited.
All whole-DLL work stays under this directory.

## Reproduce

From the Cybertank reconstruction directory:

```sh
python3 build/whole-dll/link_alias.py
```

The script compiles 56 C code units and seven C data units with the genuine
Borland C++ 3.1 compiler in headless DOSBox, then runs:

```bat
b:\bin\tlink /Twd /s /n @DLL.LNK
```

The exact response file and `.DEF` are in `alias_link/`. The DOSBox environment
sets `SDL_VIDEODRIVER=dummy`, `SDL_AUDIODRIVER=dummy`, and `DISPLAY=`. A shorter
`python3 build/whole-dll/link_alias.py --link-only` recompiles the data units
and repeats the link using the current code objects.

## Current result

| Measure | Original | Candidate |
|---|---:|---:|
| SHA-256 | `da344568e0c47006e52cc981c458a3d13be4b01aeb3d720440636809d44e0801` | `810169aa687822369cf91b83c3d746f50191e4603f170624ab69483d583c2b6c` |
| File size | 129,698 | 127,868 |
| NE segments | 25 | 18 |
| Automatic data segment | 24 | 17 |
| Parsed relocation sites | 4,864 | 4,833 |
| TLINK errors / unresolved | unknown | 0 / 0 |

The 414 formerly unresolved data names represent 312 distinct mapped offsets;
102 names alias the same storage. The data units define one C public per
distinct offset. The fields that need loader relocation use typed C far-pointer
initializers. All 358 representable distinct data pointer sites have matching
candidate relocation positions. The original NE parser reports 25 relocations
at segment 23 offset zero, although one four-byte field can hold only one;
the other 24 entries are duplicate chain interpretations. One original pointer
at `000B:0108` crosses a recovered public at `000B:010A`, so its four bytes
remain raw pending an overlapping-symbol representation in C.

### Code segments

Raw byte matches compare each candidate segment with the original at the same
segment-relative offset; relocation operands and shifted content count as
different bytes.

| Segment | Original size | Candidate size | Matching raw bytes | Matching relocation sites |
|---:|---:|---:|---:|---:|
| 1 | 4,028 | 4,012 | 77 | 20 / 249 |
| 2 | 9,338 | 9,338 | 8,548 | 620 / 620 |
| 3 | 7,679 | 7,679 | 6,975 | 431 / 431 |
| 4 | 6,727 | 6,731 | 5,934 | 414 / 429 |
| 5 | 5,288 | 5,280 | 521 | 49 / 312 |
| 6 | 7,788 | 7,788 | 5,843 | 423 / 513 |
| 7 | 27,785 | 27,785 | 19,549 | 1,417 / 1,912 |
| 8 | 405 | 405 | 389 | 9 / 9 |

Five of eight code sizes match. Segments 1, 4, and 5 still differ by -16, +4,
and -8 bytes respectively. Separating four already verified segment-4 helper
functions into their own link units reduced the segment-4 size delta from +42
to +4; a C type-preserving alias for two views of the same user pointer changed
segment 5 and still needs byte-level reconciliation.

### Recovered data ranges

The candidate currently merges the seven recovered data ranges into NE segment
17. Their individual C-unit offsets and comparisons are:

| Original segment | Original size | Candidate location | Matching raw bytes | Matching distinct pointer sites |
|---:|---:|---:|---:|---:|
| 9 | 2,914 | `0011:011A` | 2,914 | 21 / 21 |
| 10 | 855 | `0011:1368` | 855 | 48 / 48 |
| 11 | 2,136 | `0011:16C0` | 2,136 | 46 / 47 |
| 12 | 411 | `0011:1F18` | 411 | 0 / 0 |
| 13 | 214 | `0011:20B4` | 214 | 0 / 0 |
| 14 | 4,265 | `0011:218A` | 4,265 | 217 / 217 |
| 23 | 1,771 | `0011:0C7C` | 1,723 | 26 / 26 |

The current C definitions preserve exact storage sizes and nearly all pointer
sites, but use packed byte fields where source types have not been established.
They are not yet exact recovered type definitions. Segment 23 has 48 changed
raw bytes from TLINK's pointer-chain representation.

## Remaining differences

Borland large-model near globals link cleanly when grouped, but TLINK emits
them in one data NE segment. Separate `far` C globals reproduce segment lengths
9–14, yet 821 code fixups overflow because the verified code contains near
references to those names. Giving the near C units separate groups left 187
fixup overflows and expanded the grouped data beyond the original layout.
Separate C data classes and groups for both code and data units caused 905
fixup overflows.
Compiling a probe with Borland's huge model emitted a separate data segment but
increased the first code unit by 320 bytes, so it does not preserve the verified
code. A C-only segment/group layout matching the original while linking every
near reference is still needed.

The candidate's `.DEF` keeps both export names and ordinals; the first export
points to candidate segment 17 rather than original segment 24. The candidate
imports five module names, versus four in the original, because the current SDK
libraries contribute `.DLL`-suffixed names. NE metadata, relocation targets,
the three code lengths, and the final whole-file hash remain unmatched.
