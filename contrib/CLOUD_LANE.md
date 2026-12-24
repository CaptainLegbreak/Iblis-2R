# Starting a chat in a cloud sandbox

From nothing to the first claim: about five minutes, most of it downloads. Everything runs in the sandbox (`cl.exe` under Wine);
nothing runs on the owner's PC. A sandbox is lost when its session ends, so a new session starts here again.

## 1. The image

The project works on build **91923** since 2026-12-24. The image is Blizzard's Release `D2R.exe` of that build, unchanged, named
`d2r91923.exe` (sha256 `820f0ef2debb0cb2df0c575a84500c188bcf53839598d55782f788683c6a2a05`). An older `d2r95032...` file, or
`D2R-decoded-analysis`, is the wrong one: the tools refuse it.

It is in the owner's Google Drive, folder **Gamer mods**, as a split 7z:

| File | Bytes | sha256 |
|---|---:|---|
| `d2r91923.7z.001` | 4,194,304 | `79f174f41ce26a6c0c052feb1b18ebf752d4bcdb83d289c481e2520f0635430c` |
| `d2r91923.7z.002` | 3,604,118 | `d6bf138b2c359104c9e9235ec159226a548c43cc7b222b65372dfc8dcbe31f90` |

Any one of these gets it into the sandbox:

- **The Drive connector** (checked 2026-12-24): search for `title contains 'd2r91923.7z'`, download both files, and copy what the
  connector saved to `~/parts/` under the names above (it saves them under names of its own; tell them apart by size). A plain
  `curl` to Drive doesn't work: the sandbox's network refuses it.
- **Attached to the chat** by the owner: the two parts, or the exe.
- **The owner's PC**, when the chat is linked to it: `C:\Users\Capta\Downloads\d2r (1).exe` is the same file.

## 2. Set up

    git clone <this repo> ~/iblis-2r && cd ~/iblis-2r
    contrib/bootstrap_cloud.sh ~/parts/d2r91923.7z.001 <your name>      # or the path of d2r91923.exe
    unset TMPDIR                                                         # Wine crashes with the one some sandboxes set

It joins the parts into `~/image/d2r91923.exe`, installs Wine, msitools and capstone, downloads the MSVC 14.28 toolset (accepting
Microsoft's Build Tools licence is the owner's call), checks the image and ends with the self-test, which must reproduce a function
byte for byte. If setup says the image is not build 91923's, compare its sha256 with the one above before anything else.

A session that worked on 95032: pull main, get the new image, and run `python3 tools/setup.py --image ~/image/d2r91923.exe`. Every
address has changed, so start with a new `work/` folder and claim again.

## 3. Work

    export IBLIS_CHAT=2r-<four characters>          # your own: `grep -r <id> queue | head -1` must print nothing
    python3 tools/grind.py --chat $IBLIS_CHAT       # do its NEXT line, run it again

- A chat may hold **25** functions at a time and top up whenever it has finished some (`claim.py`; `--count 10` for fewer). A claim
  goes stale after 8 hours.
- What to take: AGENTS.md, "Families first" and "Pace". `board.py --open 10` shows who holds what.
- Lanes never share a chat id and never touch each other's `work/<VA>/`.
- Hand in whole batches: one `submit.py <VA> <VA> ...`, one `release.py --batch <file>`, one `claim.py`.
- Before the session ends, submit or release everything you hold (`release.py <VA> --untried "<why>"` for what you never compiled).
- Don't import `tools/claim.py` from Python: it claims a batch as it loads. `tools/workqueue.py` has the helpers.
- Never commit or upload the image, its parts or anything extracted from it.

Reading our code against the original: `contrib/objdis.py work/<VA>/candidate.obj <name>` prints what the compiler made, and
`contrib/pgodis.py work/<VA>/candidate.obj 0x<VA>` shows both sides after the PGO normalisation, with the differences marked.
`contrib/families/` has a generator for each family solved so far.

## The Debug program (optional)

The Debug build of the same source inlines nothing and keeps every assert, so it shows what a function calls before LTCG folds it
together. About 9,900 functions are paired with it; their briefs give the address. In the same Drive folder:

| File | Bytes | sha256 |
|---|---:|---|
| `d2r91923-debug.7z.001` | 4,194,304 | `dc650547f6a27692d09dd13b034d035b0fbd5e27402474cdb4c775eb06682f9a` |
| `d2r91923-debug.7z.002` | 4,194,304 | `3293794a057cbd0ea7bec8894a74f7b6c6bea86808af4ff005e7634528336e51` |
| `d2r91923-debug.7z.003` | 4,194,304 | `4f73360df9fa867a9f0739903332fc5556ebb5eddd167a18222570619c58f19e` |
| `d2r91923-debug.7z.004` | 4,194,304 | `ccd15d206c2b62eea959a5e0b36ecba5d83c7a386b67ea15bbbce5db21f0329c` |
| `d2r91923-debug.7z.005` | 2,381,954 | `81e5e7c89e269fb6a4aa6b325fbd0361df6c0b0c99f0e59472b4af1cb2bd6f19` |

    7z x ~/parts/d2r91923-debug.7z.001 -o$HOME/image         # d2r91923-debug.exe, 171 MB, sha256 1785a2d3...
    python3 tools/debugdis.py <VA>                           # the Debug version of this image's <VA>

It is for reading only: nothing is matched against it.
