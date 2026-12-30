# Cybertank 2.0 for Worldgroup 3 DOS: whole-DLL reconstruction

`INFCT.DLL`, 130,052 bytes, SHA-256 `1bec69614c338cbf175d1fd8a492d0d5c6ef7e444d1e2215504b71d73c679086`.
The rebuilt file is byte-identical to the one in `Cybertank 2.0 DOS.zip` (`INFCT.ZIP` / `INFCT.DLL`).

    python3 build.py        # clean, stage, compile, link, compare; exits with the status of cmp -s

Every generated file is deleted first. The build runs in headless DOSBox Staging. Only this directory is written.

## Sources

| File | Code / data segment | Contents |
|---|---|---|
| `CYBTANK.H` | | record layouts (with size checks), variables, prototypes |
| `G02.C` | 2 / 9 | module entry points, menu, nightly run, demo counter (18 functions) |
| `G03.C` | 3 / 10 | weapons and firing (12) |
| `G04.C` | 4 / 11 | the tank shop, mechanoid creation (27) |
| `G05.C` | 5 / 12 | messages, distances, damage (25) |
| `G06.C` | 6 / 13 | real-time ticks (17) |
| `G07.C` | 7 / 14 | player commands (61) |
| `G08.C` | 8 / 15 | activation (3) |

That is 163 functions, all in C. The C has no inline assembly, no `__emit__` and no byte dumps, and nothing is patched
after TLINK. The comment above each function is its segment:offset in the DLL. Message numbers come from the vendor's
own `INFCTMSG.MSG` through the SDK's `WGSMSX.EXE`. Names of functions, variables and fields are ours, not the author's.

`G08.C` and `INFCT.DLL` contain the activation table, and `INFCTMSG.MSG`, `orig/` and the libraries are vendor files.
**Do not publish or commit those.** `prepare.py` stages the vendor files again on each build, `G08.C` is kept by hand.

## Toolchain

| Tool | Version | SHA-256 starts |
|---|---|---|
| `BCC.EXE` | Borland C++ 5.01 (its banner says 5.0) | `538956c320d6835f` |
| `TLINK.EXE` | 7.1.32.2, from the same kit | `56119244595b4568` |
| `MATHH.LIB` | Borland C++ 5.01 | `147253ccf4a88be1` |
| `FPDMY.OBJ`, `PHAPI.LIB` | Phar Lap 286 DOS-Extender 3.12, BC4 set | `a06d4598b3090723`, `9a3858381611d55b` |
| `TASM.EXE` | 4.0, for the start-up object only | `30b5dd70bb8d9770` |
| headers, `.DEF` files, `WGSMSX.EXE` | Worldgroup 3.00 DOS SDK | |

- Compiler flags are the SDK's own (`GCRULES.MAK`, `OS=DOS MODEL=P`):
  `-2 -DGCDOS -DGCDOSP -DPACSOFT -P-c -d -DTSC_C -mh! -h -Tt -K -c -Ob -Oe -Os -k- -Ol -Op`. Only the warning switches differ.
- Borland C++ 4.52 and three 5.0 builds (October 1995, January 1996, release) were tried and rejected: they turn
  `test word ...,1` into `test byte ...,1`, the DLL does not.
- Link order: `C0WGDLL FPDMY G02..G08`, then `PHAPI WGSERVER GALGSBL GALME MATHH`, `/m /n /s /Twd`, `NODEF.DEF`.

### One reconstructed input: the start-up object

The SDK links `bc5\lib\c0phdll.obj`, and no copy of that Phar Lap object is known here. `C0WGDLL.OBJ` replaces it. It is
assembled from this workspace's reconstruction (`research/dos-gsbl-wg3/src96/c0wgdll.asm`) plus the empty `FARORDER`
segment, the same object as in the exact Fazuul build. So "no assembly" holds for the game's code, not for
this start-up object, which is an assembly file in `C0WGDLL.ASM`.

## What changed from 1.1 to 2.0 (DOS)

Behaviour:

- **Player's manual.** New option `DOCRPT` (message 36, so every later message number is one higher). Menu entry 6 now
  shows the manual (state 6), and the Hall of Heroes moved to 7. Hang-up closes the file in the new state too.
- **Demo.** It expires after more than 21 days (was 14). `count_demo_day` has a new argument: the first start of an
  unregistered copy calls it with 1, which wipes the player and tank files at once. The nightly run passes 0.
- **Expiration notice.** New function `send_expiration_notice` (2:2619) sends the local "Sysop" an e-mail that
  bears the vendor's address as its sender, through `simpsnd` of `GALME`, whenever the demo is reset.
- **Activation.** 21 built-in activation records (12 in 1.1).
- The menu heading shows "3.0" (was "1.2"), and the expiry audit line reads "CYBERTANK -  DEMO EXPIRED".

Port to Worldgroup 3:

- Btrieve calls became the `dfa*` functions, `setmem` became `memset`, `user[]` became `usroff()`.
- Imports are `PHAPI`, `WGSERVER`, `GALGSBL`, `GALME` (were `DOSCALLS`, `PHAPI`, `MAJORBBS`, `GALGSBL`). The only export
  is `_INIT__INFCT`; 1.1 also exported `BCC286_EXE`.
- 18 segments instead of 25.

Source form: many `else` chains became "message, send, return" guards, G02's zero-initialised variables lie in
the opposite order, and floating constants that were variables in our 1.1 source are plain literals.

Bugs of the original, kept: `shop_message` tests `message == -1` although callers pass -1 in the other argument when
there is nothing to show; `victory_text` calls 95 to 99 percent "easily defeated"; "Manaul" is misspelt.

## Verification

- `python3 build.py`: 7 of 7 units compile without errors, TLINK exit 0, `cmp -s` exit 0, SHA-256 as above.
- `build.py` checks the SHA-256 of the reference it extracts from the archive before it compares.
- Not done: the DLL was not run in a Worldgroup system. Identity with the shipped file is the whole claim.
