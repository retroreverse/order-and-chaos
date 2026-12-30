# Order & Chaos "6.25 DOS" / order-and-chaos-dos: HANDOFF (2026-12-23)

**Status: byte-identical.** `NTHORDER.DLL` is TLINK's own output, `cmp -s` exit 0. No post-link step.

| | |
|---|---|
| Archive (read only) | `2 Modules/Games/Order&Chaos/Order&Chaos 6.25 DOS.zip`, inner `NTHORD.ZIP` |
| DLL | 257,685 bytes, dated 1997-04-01 20:18; its version string is 1.00.2 |
| SHA-256, built and released | `94bd68d8bbdf44f0f21c5749564d229aba096eb44761d755c832ae38b19e619f` |
| Segments | 9 of 9 equal; 11,202 of 11,202 relocation records equal; header and NE tables equal |

    python3 build.py      # deletes obj/, ref/ and out/, rebuilds, compares; exit 0 = identical (about 15 s)
    python3 compare.py    # against a fresh extraction: whole file (cmp -s), then segment by segment

## Files

- `SRC/OCWORLD.C` (segments 2, 5), `OCNEWS.C` (3, 6), `NTHORDER.C` (4, 7), in link order; `OCDEFS.H` (records,
  prototypes), `OCTABLES.H` (fixed tables, a static copy in each module), `WORLDVAR.H`, `MAINVAR.H`, `NTHORDER.DEF`.
  No inline assembly, no byte arrays, no `\x` escapes. UTF-8; the build turns it into code page 437.
- `SRC/LICENSE.H`: the constants of the two activation checks (`chkreg()`, `chkreg2()`). **Do not publish or commit it.**
  The same goes for `out/`, `ref/` and `obj/` (vendor files).
- `prepare.py` (staging, link order, options), `dos.py` (DOSBox runner), `ne.py` (NE reader).
- Written at build time: `NTHORDER.H`, the message numbers, by `BBSMSX` from the release's `NTHORDER.MSG`.

## Toolchain

Vendor tools, run in DOSBox Staging from the read-only kit `research/point-patches-fromtag/work/td/build/drive`.
`build.py` checks the hashes.

| | |
|---|---|
| Compiler | Borland C++ 3.1 `BCC.EXE` (`87c6dfbad817`), huge model |
| Linker | TLINK 5.1 (`ab8b8b96c1bd`), `/Twd /s /n` |
| Start-up object | Phar Lap 286 `BC3\LIB\C0PHDLL.OBJ` (`6a22aed8ab93`) |
| Libraries | `PHAPI.LIB` (`9a3858381611`), Major BBS 6.2 `GALIMP.LIB` (`f2dbdf67b221`), `GSBLIMP.LIB` (`b2d1d7eba42b`) |

Flags: `-2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op`, plus `-w- -g0 -j250` (messages only).

**Two link errors are expected.** Three functions use floating point, and no floating-point library is linked. TLINK
reports `FIDRQQ` and `FIWRQQ` as undefined, counts them as 0 and writes the DLL all the same. Those zeros are in the
released DLL, so its author's link was the same in effect. With `FP87.LIB` the errors remain (others) and the DLL
grows. `build.py` accepts exactly these two messages and fails on any other.

## What is certain and what is not

- The match proves code and data. File names, most names of functions and variables, comments and layout are ours.
  Record fields are named after the labels of the game's own editor screens where it has them; `spare` fields are
  never read by the code.
- Variables marked "not used" in `NTHORDER.C`, and the `rg...` copies in `OCNEWS.C`, only fill gaps of the right size:
  their types and names are guesses. So are the unused tables `guildcst` and `moonfac`.
- `nthinp()` is one function of 36 KB. The compiler's jump merging depends on the whole of it: a change of form in
  one case can move a dead jump in another. The form of case 4009 decides the bytes of cases 4001 and 4002. Functions
  behind it in the file are affected too, so they cannot be checked alone.

## Found in the original, and kept

- `ckfmax()` assigns (`fldmax=-1`) where it should compare.
- `shortest()` returns at its start; the search behind it never runs.
- Reset dialogue: the check of the pre-built villages compares `newvills` with itself; a wrong number of critters
  shows the text for armies.
- `opndata()` writes the villages' step three times, also for castles and players.
- `bldvill()` has a statement without effect, probably a lost `config.villages++`.
- `shopic()` and several others are empty in effect.

Not done: the DLL was not run on a BBS. Nothing outside this directory was changed, apart from scratch files. Nothing committed.
