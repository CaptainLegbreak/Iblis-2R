# Iblis 2R

Reconstruction of the C++ source code of Diablo II Resurrected build 91923 (patch 3.1.1, Reign of the Warlock), the unprotected
Release `D2R.exe` Blizzard published, byte for byte: 56,779 functions and 21.7 MB of code. It is the sequel to
[Iblis-Codex](https://github.com/CaptainLegbreak/Iblis-Codex), which rebuilt Diablo II 1.14d byte for byte; most of
D2R's game code is that same code, recompiled for x64.

![Function grid: one cell per function in address order, coloured by reconstruction state; the key is under the grid](docs/grid.svg)

**[Open the interactive grid](https://raw.githack.com/CaptainLegbreak/Iblis-2R/main/docs/index.html)**: hover or tap a
cell to see the function, search by address, name or file, filter by module, hide states from the key.

### Key

<!-- key:start -->
| Colour | State | Meaning | Functions | Share of code |
|---|---|---|---:|---:|
| ![#39d353](docs/key/39d353.svg) | Reconstructed | Verified: source that compiles to the original bytes | 40,948 | 40.0 % |
| ![#e3b341](docs/key/e3b341.svg) | Submitted | Matched by a contributor, awaiting verification | 86 | 0.2 % |
| ![#f0883e](docs/key/f0883e.svg) | Being attempted | Claimed by an agent right now | 269 | 1.3 % |
| ![#d2a8ff](docs/key/d2a8ff.svg) | Attempted | Tried and released; open again, starting from the closest source so far | 3,844 | 8.2 % |
| ![#58a6ff](docs/key/58a6ff.svg) | Named | Source file known and function named | 0 | 0.0 % |
| ![#39c5cf](docs/key/39c5cf.svg) | Named, no file | Function named (Iblis-Codex pair or curated), source file not identified yet | 0 | 0.0 % |
| ![#a371f7](docs/key/a371f7.svg) | Located | Source file known, placeholder name | 19 | 0.2 % |
| ![#f85149](docs/key/f85149.svg) | Unknown | No source file or name yet | 6,228 | 33.0 % |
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
| `build/library_functions.json` | The 965 Microsoft runtime functions found by identity |
| `build/codex_pairs.json` | Functions paired with an Iblis-Codex (1.14d) body |
| `names.csv` | Every function's address, name, name tier, evidence, module, file and note |
| `Source/` | Blizzard's source tree as far as it is known; `Source/Include/D2Assert.h` is the verified retail assert |
| `docs/` | The grid, [MATCHING_LESSONS.md](docs/MATCHING_LESSONS.md), [STYLE.md](docs/STYLE.md), owner notes per contributor |

## Image

The image is **not included** in this repository. It is the Release `D2R.exe` of build 91923, unchanged:

| | |
|---|---|
| Build | 91923 (patch 3.1.1, Reign of the Warlock), configuration Release |
| Architecture | x86-64 (AMD64) |
| Image base | 0x0000000140000000 |
| Size of the file | 31,191,248 bytes |
| SHA-256 | `820f0ef2debb0cb2df0c575a84500c188bcf53839598d55782f788683c6a2a05` |
| Functions | 105,300 unwind entries → 49,005 roots, plus 7,855 leaf functions with no unwind entry |
| Compiler | MSVC 19.28 (VS2019 16.9), **LTCG** |

The project worked on build 95032 (patch 3.4) until 2026-12-23. That program is protected: its start values, resources and import
table are not in the file, and 269 functions carry anti-tamper code. 91923 has all of it in the clear, and 95 % of the verified sources
match there too. [docs/BUILD91923.md](docs/BUILD91923.md) says how it was moved.

## What makes this build different

- **Retail asserts.** Blizzard's asserts survive, but without file, line or message: a failed assert reports only its
  return address and exits. So almost no source file names remain in the image (13 game files are known), and
  `D2_ASSERT(expr)` expands to three calls (`Source/Include/D2Assert.h`, verified by `UNITS_GetRoom`).
- **Link-time code generation.** Small functions are inlined across source files. A candidate reproduces that by
  defining the inlined callee `inline` in its own unit; per-function matching with the plain compiler still works
  (`UNITS_GetRoom` at 0x140237CA0 was the first match, with `PATH_GetRoom` inlined from Path.cpp).
- **Nothing is hidden.** Unlike the protected retail program, the image holds all code, start values, resources and imports.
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
