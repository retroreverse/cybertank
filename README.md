# Cybertank (`INFCT.DLL`)

Unified MajorBBS / Worldgroup source repository (DOS + NT + support utilities).

## Status Summary

| Field | Value |
|---|---|
| **Module / Game** | Cybertank |
| **DLL / Binary ID(s)** | `INFCT.DLL` |
| **Version(s)** | 1.2 (DOS) / NT |
| **DOS Platform** | Yes (BC++ 3.1 NE16) |
| **NT Platform** | Yes (BC++ 5.0 PE32) |
| **DOS Byte-Exact** | Whole-DLL Exact (`cmp -s` exit 0) |
| **NT Byte-Exact** | Whole-DLL Exact (`INFCT.DLL`, `cmp -s` exit 0) |
| **Humanization** | Full (Paladine-polished) |
| **Source Unification** | DOS 1.2 & 2.0 (`dos-whole/`, `dos-20/`) + NT (`nt-whole/`, Paladine whole-DLL byte-exact) + `utils/infctmap/` |
| **Support Utilities** | `INFCTMAP.EXE` (byte-exact) |

## Build & Verification

```bash
python3 build.py                 # build & verify all targets (DOS, NT, utils)
python3 build.py --target dos    # DOS only (or BUILD_TARGET=dos)
python3 build.py --target nt     # NT only  (or BUILD_TARGET=nt)
python3 build.py --target utils  # support utilities only
```

Original per-target handoff and recovery notes are preserved in `dos/`, `nt/`, `utils/`, or `docs/`.

## Known Original Bugs & DOS/NT Divergences (For Future Light-Patch Pass)

> Kept verbatim in this repository to preserve byte-exactness (`cmp -s` exit 0). Planned for cleanup in a future light-patch branch.

- **Obsidian DOS vs. NT Audit Findings (P0/P1/P2):**
  - **P1 (NT `N-02`):** Missing general record on first run triggers forced wipe of all accounts/tanks and emails an 'Expiration Notice' to the vendor.
  - **Layout:** DOS vs NT Btrieve strides differ (accounts 125→132 B, tanks 350→592 B, map 1026→1028 B vs shipped 1026 B `INFCTMAP.DAT`).
- **Preserved original bugs / `(sic)` quirks:**
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
  - `G03.C`: /* (sic) Shared branch target preserves Borland jump layout. */
- **Documented match-only forms, quirks & divergences (from original handoff/recovery docs):**
  - *Verified result:*
    - Zero inline assembly, `__emit__`, post-link patches or raw hex byte runs.
  - *Read this first:*
    - CodeBase 5.0 and CodeScreens**: `discmaster.textfiles.com`, `07.iso`, folders
    - LGCOMM**: `4 Source Code & Development/MajorBBS/MajorBBS 6.12 Dev Kit.zip`

## Version History (Git Tags)

- **`v2.0`:** Cybertank v2.0 (INFCT.DLL DOS byte-exact)
- **`v2.1`:** Cybertank v2.1 (Unified DOS + NT INFCT.DLL byte-exact + infctmap)

## Preservation & Rights Disclaimer

I claim **no ownership, copyright, or rights of any kind** over this software or this reconstructed source code. All rights remain with the original author(s) and rights holder(s).

This full decompilation is shared solely for historical preservation, education, bug fixing, and keeping decades-old software running on modern systems where the original source code is no longer publicly available. With modern LLMs, anyone can already decompile legacy binaries like this on their own—by sharing the finished reconstruction, I hope to save others from repeating the exact same compute-heavy experiments, wasting time, money, and electricity, and driving up power and GPU prices for everyone else.

- **If you are the original rights holder and lost your source code:** You are completely free to take this reconstruction and make it your own.
- **If you are the original rights holder and do not want this code hosted here:** Please contact me and I will gladly remove the reconstructed source code right away. If removed, I will replace it with a deterministic decompiler and script pipeline so that anyone who already owns an original binary can regenerate the code locally without needing an LLM—avoiding the wasted power, money, time, and hardware/energy cost of repeating the work.
