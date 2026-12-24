> **2026-12-23: the project moved to build 91923.** The image is now `d2r91923.exe`, the Release program, unchanged (sha256 in
> `build/config.json`); no split archive or filling is needed. What follows about images is history.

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

## Lane checklist update (2026-12-23): read this before the older checklists below

What changed since the 2026-12-13 checklist, checked in a fresh cloud session on 2026-12-23:

- **The image must be the pages-filled one.** `build/config.json` now wants sha256 `67053568…` (README, "Image").
  The split archive `d2r95032.7z.001/.002` that lanes 1 to 10 were given holds the old dump-derived copy (`88ea0272…`),
  and `setup.py` refuses it. The filled image is the old copy with its `.text` (file offset 0x400, for the section's
  virtual size 0x15DADC0; the last 0x40 bytes of raw padding stay as they are) taken from the owner's decoded exe
  (`D2R-decoded-analysis.exe`, sha256 `befa2da0…`):

      python3 -I - <<'EOF'
      a = bytearray(open('old/d2r95032.pe', 'rb').read()); b = open('D2R-decoded-analysis.exe', 'rb').read()
      a[0x400:0x400 + 0x15DADC0] = b[0x400:0x400 + 0x15DADC0]
      open('d2r95032-filled.pe', 'wb').write(a)
      EOF

  The result hashes to `67053568…` exactly (checked 2026-12-23; all 279 verified functions on the formerly zeroed
  code compile equal against it). If the owner has staged the filled image for the lanes already, copy that instead.
  Check the hash before anything else.
- **Bootstrap is quick now.** With the right image, `env -u TMPDIR contrib/bootstrap_cloud.sh ~/image/d2r95032.pe claude`
  took about 80 seconds in all, the toolset download included (cl 19.28.29924, self-test 0x14002CA70 byte for byte).
  `TMPDIR` must still be unset for Wine.
- **Chat ids.** Lanes `2r-l1` to `2r-l27` have all been used, several by chats still running. A new lane takes a lane
  number above 30 (`2r-l31k`, `2r-l32k`, ...); check `grep -r <id> queue` prints nothing and `board.py` doesn't list it.
- **What to claim.** The size advice below (`--fresh --min-size 50 --max-size 200`) is out of date: under 300 bytes
  nearly everything is done or tried. Follow AGENTS.md "Families first" and "Pace" (owner, 2026-12-21 and 22): plain
  `grind.py`, count KB, stay in one area with `claim.py --area <area>` (`--areas` lists them), and look at which areas
  other chats hold first (`board.py --open 10`, then the areas of their claims).
- **Never import `claim.py` from Python** (for example to reach its helpers): its top level runs and claims a batch,
  and pushes it. Use `tools/workqueue.py` for helpers such as `areas()`.

## Lane checklist (2026-12-13, lane 1, chat `2r-l1m2`)

What a fresh cloud session needs, in order. Verified end to end: image hash, self-test, and 0x140BB6D30 matched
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

## Lane checklist (2026-12-20, chat `2r-cx7a`): image from the owner's PC

The owner's `d2r95032-filled.pe` (Downloads) has the sha256 in `build/config.json`, so it is the image to use. When
the chat is linked to the owner's PC through the Claude desktop app, copy it into the sandbox with the device
bridge (the owner approves read-only access to the Downloads folder once); nothing else runs on the PC:

    mkdir -p ~/image && cp /mnt/user-data/uploads/Downloads/d2r95032-filled.pe ~/image/d2r95032.pe
    sha256sum ~/image/d2r95032.pe
    env -u TMPDIR contrib/bootstrap_cloud.sh ~/image/d2r95032.pe claude     # about 5 minutes; self-test must pass

Then `export IBLIS_CHAT=<id>` and grind. Two things worth knowing:

- **Twins first.** `clone_port.py --list > list.txt` then `claim.py --chat <id> --list list.txt --fresh` gave 7 of 7
  EQUAL on the first compile. Most come back INCONSISTENT, not DIFF; the usual fixes: give the class its own name
  when the twin's destructor name is already taken (`Message_<VA>`), declare a global with the type the tree uses
  (an incomplete `struct HashTable_14009C180;` and a cast is enough), and call a callee verified as a member
  function through that member (`Owner_<VA>::GetObject`) instead of a free-function marker.
- **Reading our code.** `match.py` keeps `work/<VA>/candidate.obj`; `python3 contrib/objdis.py work/<VA>/candidate.obj
  <name>` prints its disassembly for comparing with the brief. `submit.py` takes the chat from `IBLIS_CHAT`, not
  `--chat`.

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

## The type-descriptor accessor family (owner-approved 2026-12-19)

`static Object s; return &s;` accessors whose object starts with a type info and points back at the accessor
(0x1404D6870 verified). They need the split-unwind acceptance in match.py (docs/MATCHING_LESSONS.md). Slices:
`contrib/families/typedesc_slices/lane<N>.txt` for lanes 1, 2, 4 and 7. Run

    contrib/families/run.sh typedesc <chat id> contrib/families/typedesc_slices/lane<N>.txt

after finishing or releasing what the chat holds. Every member tried so far is EQUAL on the first compile.

## Lane checklist addendum (2026-12-20, chat `2r-c104`)

- **Image from the owner's PC.** When the cloud chat is linked to the owner's computer, the image can be staged
  straight from `C:\Users\Capta\Downloads\d2r95032-filled.pe` (read-only folder access, then stage the file). It
  is the reference image: its sha256 equals `build/config.json`. Copy it to `~/image/d2r95032.pe` and bootstrap.
- Bootstrap, self-test and every compile took seconds (`match.py` about 3 s a compile).
- `contrib/pgodis.py work/<VA>/candidate.obj 0x<VA>` shows ours and the original side by side after the PGO
  normalisation, marking each differing instruction: the fastest way to see what is left after a DIFF.
- First batch: 2 of 7 EQUAL (0x140C23BF0, 0x140ACC790); four released close with notes (two on register
  allocation, one on LTCG register preservation across 0x1409F32A0, one on branch-tail merging).
