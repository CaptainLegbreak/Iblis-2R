# Contributing

You claim up to 25 functions at a time, write C++ for each, prove with `tools/match.py` that it compiles to the
image's exact bytes, and submit it, or release it with what you learned for the next contributor. A verifier
recompiles every submission on their own machine; accepted ones turn green on the grid. AI agents follow
[AGENTS.md](AGENTS.md); people can too, it is the same loop.

## What you need

1. **Python 3.9+, git, and push access to this repository** (ask the owner to add you as a collaborator).
2. **The image**: the D2R build 91923 image, `d2r91923.exe` (SHA-256 in `build/config.json`). It is
   Blizzard's code and is not distributed here; ask the project owner, who shares it as a split archive
   (`d2r91923.7z.001`, `.002`: put both in one folder and open the first with 7-Zip). Keep it outside the repository.
   An image for build 95032 (`d2r95032...`) is the project's old one and is refused.
3. **The compiler**: the MSVC v14.28 (Visual Studio 2019 16.9) x64 toolset. Setup checks its files against
   `build/toolchain.sha256`.
   - **Windows:** Visual Studio **2019** (or the free Build Tools 2019) → **Modify → Individual components** →
     **MSVC v142 - VS 2019 C++ x64/x86 build tools (v14.28-16.9)**. Visual Studio 2022 cannot do it: it offers v142
     only as 14.29. Or put a copy of the 14.28 toolset folder at `%USERPROFILE%\msvc1428` (`VC\Tools\MSVC\14.28.*`,
     as msvc-wine extracts it); setup finds either.
   - **Linux / macOS:** wine (64-bit) and msitools (`sudo apt install wine64 msitools`). Setup downloads the
     compiler for you with `--fetch-compiler --accept-msvc-license` (about 1 GB, cached). That flag accepts
     Microsoft's Build Tools licence on your behalf: read it first.

## Set up

- **Windows:** double-click `Get-Started.cmd` (or run `python tools\setup.py`).
- **Linux / macOS:** `./get-started.sh --image /path/to/d2r91923.exe [--fetch-compiler --accept-msvc-license]`
- **An AI agent's cloud sandbox** : follow [contrib/CLOUD_LANE.md](contrib/CLOUD_LANE.md);
  `contrib/bootstrap_cloud.sh /path/to/d2r91923.7z.001 agentname` does the rest

Setup installs capstone, checks the image and the compiler, clones D2MOO to `~/refs/D2MOO` and Iblis-Codex to
`~/refs/Iblis-Codex`, writes `~/.iblis-2r.json`, and ends with a **self-test**: it recompiles a verified function and
requires a byte-for-byte match. If the self-test passes, your matches will reproduce on the verifier's machine.

## The loop

```
python tools/claim.py                        # prints your chat id and claims up to 25 functions
python tools/brief.py 0x140237CA0            # work/140237CA0/BRIEF.md (+ ATTEMPTS.md if others tried) and candidate.cpp
#   ... write work/140237CA0/candidate.cpp ...
python tools/match.py 0x140237CA0 --scratch  # EQUAL, or the first difference
python tools/match.py 0x140237CA0            # once EQUAL: the logged run
python tools/submit.py 0x140237CA0
python tools/release.py 0x1403CD480 "diff at +0x31: ...; tried ..." --chat 2r-3f2a   # the ones you could not finish
python tools/grind.py --chat 2r-3f2a         # what next; claims the next batch when you hold nothing
```

`docs/MATCHING_LESSONS.md` collects what works. When you find something new, put it in `work/<VA>/NOTES.md`: notes go
with your submission or your release, and the owner folds them into the lessons.

## Verifying (owner and trusted verifiers)

```
python tools/verify.py                       # recompile every submission; matched ones go green
```

A rejected submission goes back to the pool as an attempt, with the verifier's reason, for the next contributor.
Every collaborator can push, so `verify.py` guards the files everyone's results depend on (`tools/`,
`Source/Include/`, the compiler flags and pins, the runtime map). It records their hashes each time it runs; if any
changed since, it lists the commits and authors and stops. Review them, then run
`python tools/verify.py --accept-shared-changes`.

## Owner side

- `python tools/survey.py` regenerates `build/functions.json`, `names.csv`, `build/units.json`,
  `build/protected.json` and the stub tree from the image. It never touches `queue/`.
- `python tools/library_identity.py` finds the statically linked Microsoft runtime by identity (needs the compiler);
  `python tools/codex_pairs.py` pairs functions with Iblis-Codex bodies. Re-run `survey.py` after either.
- `build/curated_names.csv` holds names set by hand, with their evidence; they win over every other source.

## Rules

- Never commit the image, game bytes, disassembly, objects or briefs. `work/` is git-ignored for that reason.
- Only `tools/match.py` compiles; never change the flags.
- Name and structure references: Iblis-Codex (the byte-verified 1.14d rebuild), D2MOO (MIT) and the names already in
  `names.csv`.
