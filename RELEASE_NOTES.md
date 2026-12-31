# Release Notes — Order & Chaos v1.00.2 — Worldgroup 3.x NT Port (`NTHORDER.DLL`)

## What's Fixed / New in This Release

- **New Worldgroup 3.x NT Port:** Added a native 32-bit Worldgroup 3.x NT build of `NTHORDER.DLL` (159,744 bytes, exporting `_init__nthorder`) using Borland C++ 5.0 (`BCC32` + `TLINK32`) along with `nt/build.py`, `nt/BUILD.BAT`, `nt/NTHORDER.DEF`, `nt/NTHORDER.H`, and `nt/wg3_compat.c`.
- **Freshly Compiled Message Catalog:** Built `NTHORDER.MCV` (102,821 bytes) from the original `NTHORDER.MSG` using `WGSMSX.EXE`.
- **Unified Single-Source Tree:** Minimal `#ifdef GCWINNT` guards in `SRC/OCDEFS.H`, `SRC/MAINVAR.H`, `SRC/WORLDVAR.H`, `SRC/OCWORLD.C`, and `SRC/NTHORDER.C` keep the original MajorBBS 6.25 DOS `NTHORDER.DLL` (257,685 bytes) 100% byte-identical (`cmp -s` exit 0).

## DOS vs NT Behavioral & Compatibility Choices

- **256-Line Safety:** Uses `usroff()` (via `USR(n)`) on Worldgroup 3.x NT instead of direct `user[]` array indexing across all 14 cross-channel references, and ensures `othptr` is initialized via `USR(play->online)` in `saychan()` before dereferencing `othptr->state`.
- **Per-Channel VDA Sizing:** Calls `dclvda(sizeof(struct vda))` on Worldgroup 3.x NT instead of the hardcoded 16-bit DOS size (`793` bytes).
- **Btrieve / DFA Compatibility:** `nt/wg3_compat.c` maps legacy DOS Btrieve calls (`opnbtv`, `setbtv`, `rstbtv`, `acqbtv`, `agtbtv`, `insbtv`, `dinsbtv`, `updbtv`, `delbtv`, `clsbtv`, `stpbtv`, `absbtv`, etc.) to Worldgroup 3.x DFA APIs (`dfaOpen`, `dfaSetBlk`, `dfaAcqEQ`, `dfaInsert`, `dfaUpdate`, `dfaDelete`, `dfaClose`, `dfaStepLock`, etc.), including NULL-safe `clsbtv()` (needed because `newsbb` is never opened) and safe scratch-buffer handling when `NULL` is passed as a destination buffer.
- **Exact On-Disk Record Layouts:** All nine on-disk Btrieve/config structs in `SRC/OCDEFS.H` use `#pragma pack(push, 1)` with 16-bit `BTVINT` (`short`) fields on NT, verified at compile time in `nt/wg3_compat.c` to match the original on-disk sizes without database conversion, and the sysop field editor (`iptr` in `SRC/WORLDVAR.H` / `SRC/OCWORLD.C`) uses `BTVINT *` so 16-bit integer fields are edited cleanly:
  - `struct player` (`NTHORPLA.DAT`): 740 bytes
  - `struct terr` (`NTHORTER.DAT`): 80 bytes
  - `struct village` (`NTHORVIL.DAT`): 180 bytes
  - `struct castle` (`NTHORCAS.DAT`): 140 bytes
  - `struct army` (`NTHORARM.DAT`): 80 bytes
  - `struct alliance` (`NTHORALL.DAT`): 80 bytes
  - `struct critter` (`NTHORCRI.DAT`): 60 bytes
  - `struct msgrec` (`NTHORMSG.DAT`): 160 bytes
  - `struct config` (`NTHORCON.DAT` / `nthorder.cfg`): 110 bytes
- **Message Handle & DOS Console Compatibility:** Uses `HMCVFILE` for `nthmb`, defines `LEVEL3` (`0`) when omitted by `WGSMSX.EXE`, omits the unused DOS `textmode()` stub on NT, and provides a safe 4,000-byte `frzseg()` buffer stub in `nt/wg3_compat.c` for the DOS VGA startup/creation progress routines.
- **Activation Checks Preserved:** The original registration constants in `SRC/LICENSE.H` and check routines (`chkreg` / `chkreg2`) are preserved verbatim from the original 1.00.2 release.

## Built-vs-Copied Asset Manifest (`order-and-chaos-nt-port-nt.zip`)

### Built from Source
| File | Size (bytes) | Origin |
|---|---:|---|
| `NTHORDER.DLL` | 159,744 | Freshly compiled from `SRC/OCWORLD.C`, `SRC/OCNEWS.C`, `SRC/NTHORDER.C`, `nt/wg3_compat.c` (Borland C++ 5.0 `BCC32` + `TLINK32`) |
| `NTHORDER.MCV` | 102,821 | Freshly compiled from `NTHORDER.MSG` via `WGSMSX.EXE` |

### Copied Unaltered from Original `Order&Chaos 6.25 DOS.zip` (`NTHORD.ZIP`)
| File | Size (bytes) | Purpose |
|---|---:|---|
| `NTHORDER.MDF` | 286 | Worldgroup / MajorBBS module definition file |
| `NTHORDER.MSG` | 112,938 | Message & configuration catalog source |
| `NTHORTER.VIR` | 4,608 | Virgin Btrieve territories database template |
| `NTHORPLA.VIR` | 4,608 | Virgin Btrieve players database template |
| `NTHORVIL.VIR` | 4,608 | Virgin Btrieve villages database template |
| `NTHORALL.VIR` | 4,608 | Virgin Btrieve alliances database template |
| `NTHORCAS.VIR` | 4,608 | Virgin Btrieve castles database template |
| `NTHORARM.VIR` | 4,608 | Virgin Btrieve armies database template |
| `NTHORCRI.VIR` | 4,608 | Virgin Btrieve critters database template |
| `NTHORCON.VIR` | 4,608 | Virgin Btrieve configuration database template |
| `NTHORMSG.VIR` | 6,144 | Virgin Btrieve private messages database template |
| `NTHORSET.BIN` | 8,000 | Startup world-creation screen graphic |
| `NTHORUP.BIN` | 8,000 | Startup banner graphic |
| `NTH/NTHORDER/OLD.YAK` | 1,945 | Tavern dialogue file |
| `NTH/NTHORDER/CHATTER.YAK` | 702 | Tavern dialogue file |
| `NTH/NTHORDER/BUFFALO.YAK` | 1,183 | Tavern dialogue file |
| `NTH/NTHORDER/BIGHAIRY.YAK` | 308 | Tavern dialogue file |
| `NTH/NTHORDER/BABY.YAK` | 373 | Tavern dialogue file |
| `NTH/NTHORDER/TOWNS.DAT` | 5,691 | Town name generator data |
| `NTHORDER.DOC` | 9,836 | Original sysop documentation |
| `NTHORUSR.TXT` | 9,080 | Original player guide |
| `README.TXT` | 4,766 | Original release notes |

### Documentation
| File | Purpose |
|---|---|
| `RELEASE_NOTES.md` | This changelog, compatibility notes, manifest, and install guide |

## Sysop Installation

1. Back up any existing `NTHORDER.*`, `NTHOR*.DAT`, `nthorder.cfg`, and `NTH\NTHORDER\*` files in your Worldgroup server directory.
2. Unzip `order-and-chaos-nt-port-nt.zip` with directory structure preserved (`NTH\NTHORDER\...`) into your Worldgroup 3.x NT server directory.
3. Run Worldgroup Configuration (`WGSETUP` / `CNF`) to verify module options (`REGCODE`, `GODKEY`, `PLAYKEY`), add Order & Chaos to your menu tree, and restart the BBS (the module automatically initializes `NTHOR*.DAT` from the `.VIR` templates on first startup).
4. To reproduce the original unmodified DOS 6.25 shipping binary, check out the frozen `byte-exact-6.25` tag in this Git repository.
