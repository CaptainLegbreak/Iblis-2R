# Running a matching lane in a cloud sandbox

How the first cloud lane (chat `2r-mbav`) was set up, so more lanes can start the same way. Everything runs in the
sandbox: the toolset is downloaded there and `cl.exe` runs under Wine. No desktop or local machine is involved.

## 1. Stage the image

The owner's Drive folder holds the retail image as a split 7z (`d2r95032.7z.001`, `.002`). The plain `.pe` there is
too large for the Drive connector to download, so fetch the two parts and extract them in an empty folder:

    mkdir -p ~/img-extract && cd ~/img-extract     # both parts here
    apt-get install -y 7zip
    7z x d2r95032.7z.001 -o$HOME/image
    sha256sum ~/image/d2r95032.pe                  # must equal "sha256" in build/config.json

## 2. Bootstrap

    git clone <this repo> ~/iblis-2r && cd ~/iblis-2r
    contrib/bootstrap_cloud.sh ~/image/d2r95032.pe <agentname>

It installs Wine, msitools and capstone, downloads the MSVC 14.28 toolset (accepting Microsoft's Build Tools licence
is the owner's call), and runs the self-test (0x14002CA70 must reproduce byte for byte). A non-zero exit that comes
only from `which wine64` is harmless: Debian puts it at `/usr/lib/wine/wine64`. The sandbox is lost when its session
ends, so a new session repeats steps 1 and 2.

## Lane checklist (2026-12-13, lane 1, chat `2r-l1m2`)

What a fresh cloud session needs, in order. Verified end to end: image hash, self-test, and 0x140C31CA0 matched
and submitted on the first compile.

1. **Image.** Google Drive is refused by the cloud sandboxes' network rules (both `drive.google.com` and
   `drive.usercontent.google.com`), so don't wait on it: the owner attaches the two parts to the lane's chat instead.
   Copy them into a new empty folder and extract with `7z x d2r95032.7z.001` (install `p7zip-full`). Check the
   sha256 against `build/config.json` before anything else.
2. **Wine needs `TMPDIR` unset** in these sandboxes (`free(): invalid pointer` otherwise). Run the bootstrap and every
   tool that compiles as `env -u TMPDIR ...`, e.g. `env -u TMPDIR contrib/bootstrap_cloud.sh ~/image/d2r95032.pe claude`.
   The toolset download takes about five minutes; Microsoft's hosts are reachable.
3. **One chat id per lane**, never shared: `2r-l<N>` plus two characters of your own (lane 1 used `2r-l1m2`). Check
   that `grep -r <id> queue` prints nothing first. Claims are pushed commits, so two lanes can't hold the same function.
4. **Picking work.** The alloc_null slices are nearly used up (5 open across lanes 2, 6, 8 and 9 when lane 1 started),
   so most lanes should claim normally: `claim.py --chat <id> --fresh --min-size 50 --max-size 200` worked. Run
   `board.py --open 10` first.
5. **Before the session ends** submit or release everything held (`release.py <VA> --untried "<why>"` for what you
   never compiled), so nothing sits blocked for 8 hours.
6. Never stage, commit or upload the image, its parts or anything extracted from it.

## Lane setup with the decoded-analysis image (2026-12-14, chat `2r-c1a7`)

The owner's current image file is `D2R-decoded-analysis.exe` (sent zipped as `D2R-decoded-analysis.zip`, about
12 MB, because of sharing size limits). It is build 95032 (same PE timestamp 0x6AD81202 and size of image) but a
different file layout from the pinned `d2r95032.pe`, so its SHA-256 (`befa2da00594b25c24c1b89c5a5d113444d76c9ebda483ac87edd503e4696b88`) is not the one in
build/config.json and `tools/setup.py` refuses it. Its code is the same: 251 of 251 randomly chosen verified functions
recompiled byte for byte against it (15 report INCONSISTENT, which is old sources disagreeing with today's names, not
the image), and chat `2r-c1a7` matched and submitted 7 new functions with it. Its pointers are at 0x140000000, which
`common.unrebase` already passes through unchanged.

One command does the whole lane, Wine and all, in the cloud sandbox:

    IBLIS_ACCEPT_MSVC_LICENSE=1 contrib/cloud_lane_setup.sh /path/to/D2R-decoded-analysis.zip claude-cloud-c<N>

- Attach `D2R-decoded-analysis.zip` to the lane's chat (Drive is refused by the sandbox network); the script unzips it
  into a new empty folder and stages it at `~/image/d2r95032.pe`. A `.pe` with the pinned hash goes through
  `tools/setup.py` as before.
- `IBLIS_ACCEPT_MSVC_LICENSE=1` records that the owner accepted Microsoft's Build Tools licence for the toolset
  download (the owner said yes on 2026-12-14). Without it the script stops before downloading.
- The toolset download takes about five minutes; the pins in build/toolchain.sha256 are checked.
- It ends with `contrib/check_image.py`: setup's self-test function plus 50 random verified functions must reproduce.
  `contrib/check_image.py 250` checks more.
- Then: `export IBLIS_CHAT=2r-c<N><two characters>` (check `grep -r <id> queue` prints nothing first) and follow
  AGENTS.md. Batches of `claim.py --chat <id> --fresh --min-size 50 --max-size 200` work; `submit.py` takes VAs only.
- Every compile needs `TMPDIR` unset (the script unsets it for itself; run tools as `env -u TMPDIR python3 ...`).

What the first batch taught (0x1405C4480 and six siblings, 139 bytes each, an EnTT `basic_any`-style cast): zero the
type info through a constructor (`nIndex(0), nId(0), tName()` with an aggregate name), declare the null result before
the `if`, and read the operation function into a local before the second call (`mov rax,[rdi]; call rax`). The notes
are in each function's NOTES.md.

## 3. Work

Pick a chat id (`2r-` and four characters), `export IBLIS_CHAT=<id>`, and follow AGENTS.md: `grind.py --chat <id>`,
claim at most 7, `match.py --scratch` freely, the logged `match.py`, then `submit.py` or `release.py`. Each lane needs
its own chat id; lanes never touch each other's `work/<VA>/`.

## What the first lane found

- **The retail exe is profile-optimised (PGO).** Functions with a thread-safe static could not match: LTCG folded
  `_tls_index` and the profile moved each guard's initialiser inline. `match.py` now reproduces both
  (`tools/pgo.py`); `contrib/families/type_id.py` generates the 96-byte type-id family (402 functions) and
  `contrib/families/enum_static.py` the 159-byte enum-type singletons (127). Run one with
  `contrib/families/run.sh <family> <new chat id>`.
- **Picking work.** Claiming from a list of open 60 to 220 byte functions that do not start with the TLS guard, and
  are outside the CRT range 0x141540000 to 0x1416B0000, gave a high hit rate (`claim.py --list <file>`).
- **Patterns that matched:** vtable pointers written through marked globals with volatile stores;
  `__declspec(align(16))` on its own line above the marked declaration (on the same line `match.py` reads `align` as
  the name); assign-then-return in `lower_bound` shapes to stop key CSE; reading fields into locals to get the
  original load-before-store order; and reusing the verified tree's names and prototypes (an arena's `Allocate`, a
  recorder's `Record`) or the logged match reports INCONSISTENT.

## The alloc-and-construct null-return family (229 functions)

Cleared to match on 2026-12-13 with the byte-member form in docs/MATCHING_LESSONS.md. The open members are split by
address into one slice per matching lane, so lanes don't collide: `contrib/families/alloc_null_slices/lane<N>.txt`
(lane 1 to 9, 23 or 24 each). Run your own slice with

    contrib/families/run.sh alloc_null <chat id> contrib/families/alloc_null_slices/lane<N>.txt

A chat never gets back a function it attempted, so claim those with `claim.py --va` and generate them with
`python contrib/families/alloc_null.py gen <VA> <form>` (`forms <VA>` lists the forms to try). The non-zero-immediate
members named in the lessons are open for anyone who can stop MSVC hoisting that store.
