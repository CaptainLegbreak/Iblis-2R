# Iblis 2R

Reconstruction of the C++ source code of Diablo II Resurrected build 95032 (patch 3.4, Reign of the Warlock), the
retail `D2R.exe`, byte for byte: 57,333 functions and 22.3 MB of code. It is the sequel to
[Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex), which rebuilt Diablo II 1.14d byte for byte; most of
D2R's game code is that same code, recompiled for x64.

![Function grid: one cell per function in address order, coloured by reconstruction state; the key is under the grid](docs/grid.svg)

**[Open the interactive grid](https://raw.githack.com/CaptainLegbreak/Iblis-2R/main/docs/index.html)**: hover or tap a
cell to see the function, search by address, name or file, filter by module, hide states from the key.

### Key

<!-- key:start -->
| Colour | State | Meaning | Functions | Share of code |
|---|---|---|---:|---:|
| ![#39d353](docs/key/39d353.svg) | Reconstructed | Verified: source that compiles to the original bytes | 24,649 | 29.3 % |
| ![#e3b341](docs/key/e3b341.svg) | Submitted | Matched by a contributor, awaiting verification | 78 | 0.3 % |
| ![#f0883e](docs/key/f0883e.svg) | Being attempted | Claimed by an agent right now | 110 | 0.7 % |
| ![#d2a8ff](docs/key/d2a8ff.svg) | Attempted | Tried and released; open again, starting from the closest source so far | 1,889 | 4.0 % |
| ![#58a6ff](docs/key/58a6ff.svg) | Named | Source file known and function named | 0 | 0.0 % |
| ![#39c5cf](docs/key/39c5cf.svg) | Named, no file | Function named (Iblis-Codex pair or curated), source file not identified yet | 618 | 1.3 % |
| ![#a371f7](docs/key/a371f7.svg) | Located | Source file known, placeholder name | 33 | 0.2 % |
| ![#f85149](docs/key/f85149.svg) | Unknown | No source file or name yet | 24,017 | 47.2 % |
| ![#6e7681](docs/key/6e7681.svg) | Library | Library code, not a target: the Microsoft C/C++ runtime and third-party code (FMOD, Granny, bgs-sdk, Botan, NVIDIA NGX, bsNetwork) | 5,669 | 14.1 % |
| ![#000000](docs/key/000000.svg) | Missing | On a code page that is all zeros in the image: not a target | 1 | 0.0 % |
| ![#30363d](docs/key/30363d.svg) | Arxan | Anti-tamper code woven in after compiling: not a target | 269 | 3.0 % |
<!-- key:end -->

## How the work moves: claim up to 7, attempt, release

Contributors (people and AI agents) take functions in batches. A chat claims at most **7** functions, attempts each
one, then submits it (byte-equal) or **releases** it back to the pool with its attempt recorded: the reason, the notes,
the best distance reached and the closest source so far. The next agent to claim that function starts from there, and
the queue never hands a chat a function it already attempted. So a hard function never stalls one contributor, and it
keeps getting fresh eyes with everything learned before.

```
open ──claim.py (≤7 per chat)──▶ claimed ──submit.py (EQUAL)──▶ submitted ──verify.py──▶ matched (green)
  ▲                                  │
  └──────release.py (reason, notes, best source)──── attempted (open again; never back to the same chat)
```

A claim older than 8 hours is stale and goes back to the pool at the next claim. A submission the verifier cannot
reproduce goes back to the pool as an attempt, with the verifier's reason.

**Contributing:** start with [CONTRIBUTING.md](CONTRIBUTING.md); AI agents follow [AGENTS.md](AGENTS.md).

## What is here

| Path | Contents |
|---|---|
| `tools/` | The pipeline: `setup.py`, `claim.py`, `brief.py`, `match.py`, `submit.py`, `release.py`, `grind.py`, `board.py`, `verify.py`, `grid.py`; owner side `survey.py`, `codex_pairs.py`, `library_identity.py` |
| `queue/` | `claimed/`, `attempted/`, `submitted/`, `matched/`: the whole state of the work, as git commits |
| `build/config.json` | Image identity, the compiler, flags, claim size, current statistics |
| `build/functions.json` | Every function's address, length and state |
| `build/protected.json` | Functions Arxan's anti-tamper code was woven into (not targets), with the reason |
| `build/missing.json` | The code pages that were zero in the earlier image and the functions they cut — now filled from a verified decode of the retail `.text`; 1 function remains on a residual zero run |
| `build/library_functions.json` | The 965 Microsoft runtime functions found by identity |
| `build/codex_pairs.json` | Functions paired with an Iblis-Codex (1.14d) body |
| `names.csv` | Every function's address, name, name tier, evidence, module, file and note |
| `Source/` | Blizzard's source tree as far as it is known; `Source/Include/D2Assert.h` is the verified retail assert |
| `docs/` | The grid, [MATCHING_LESSONS.md](docs/MATCHING_LESSONS.md), [STYLE.md](docs/STYLE.md), owner notes per contributor |

## Image

The image is **not included** in this repository. It is the retail `D2R.exe` of build 95032. 105 of its code pages were zeros in the copy the project first worked
from; they are now filled from a verified static decode of the retail `.text` (`build/missing.json`):

| | |
|---|---|
| Build | 95032 (patch 3.4, Reign of the Warlock) |
| Architecture | x86-64 (AMD64) |
| Image base | 0x0000000140000000 |
| Size of image | 0x0279C000 (39.6 MB) |
| SHA-256 | `67053568747a927b8e3faa43eecbe535965e6ff4a7d74f243a0278c34f25d377` (pages-filled image; the original dump-derived copy was `88ea0272…`) |
| PE timestamp | 0x6AD81202 |
| Functions | 105,976 unwind entries → 49,324 roots (56,652 chained continuations), 134 of them exception funclets that count with their parent function, plus 7,956 leaf functions with no unwind entry (call targets, address-taken, or in a code pointer table) |
| Compiler | MSVC 19.28.29914 (VS2019 16.9), **LTCG**: 3,238 C++ objects compiled with /GL |

## What makes this build different

- **Retail asserts.** Blizzard's asserts survive, but without file, line or message: a failed assert reports only its
  return address and exits. So almost no source file names remain in the image (13 game files are known), and
  `D2_ASSERT(expr)` expands to three calls (`Source/Include/D2Assert.h`, verified by `UNITS_GetRoom`).
- **Link-time code generation.** Small functions are inlined across source files. A candidate reproduces that by
  defining the inlined callee `inline` in its own unit; per-function matching with the plain compiler still works
  (`UNITS_GetRoom` at 0x14027EBF0 was the first match, with `PATH_GetRoom` inlined from Path.cpp).
- **Missing code (now filled).** 105 of the image's 4 KB code pages were all zeros in the copy the project first
  worked from — 442 functions lost bytes to one, 319 wholly gone. They were filled from a verified static decode of
  the retail `.text` (checked against the memory dump's resident pages, 0 mismatches over 20.3 M bytes, and against
  build 93847, 30 of the recovered functions byte-identical) and re-surveyed, returning 441 functions to the pool
  (440 of them targets). `build/missing.json` now lists only 1 function on a residual zero run. Any page filled in and
  surveyed again with `tools/survey.py` brings its functions back into the queue.
- **Arxan.** 269 functions carry anti-tamper code inserted after compiling (junk bytes behind opaque predicates, or
  bytes that decode to nothing). No compiler output can match them; they are dark grey on the grid and never handed out.
- **Library code**: FMOD, Granny, bgs-sdk, Botan, NVIDIA NGX and bsNetwork (found by their source paths), ICU, libcurl,
  libvpx and the prebuilt protobuf runtime, and the Microsoft runtime (found by identity): 5,669 functions, never handed out.

## Names

Names follow Iblis-Codex's tiers (`blizzard`, `library`, `d2moo`, `inferred`, `placeholder`); the `evidence` column
says where each came from: `codex-string` and the other `codex-*` methods for Iblis-Codex pairs, `runtime-identity`
for the Microsoft runtime, `verified` for names a match proved. Everything else is `sub_<address>` until someone proves
what it is.

## References

- [Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex): byte-exact reconstruction of Diablo II 1.14d, the
  body and name reference
- [D2MOO](https://github.com/ThePhrozenKeep/D2MOO): community names and struct definitions (MIT)

## License

MIT License for this project's own work. See [LICENSE](LICENSE).

The repository holds no game code and no part of the image: addresses, lengths, names and reconstructed source only.
Names from D2MOO are used under MIT (see NOTICE-D2MOO.txt).

The game contains FreeType 2.9.1. Functions taken from its published source say so in their first lines and are used under the
FreeType License (see NOTICE-FreeType.txt); the reconstruction claims above do not cover them.
