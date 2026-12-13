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

## 3. Work

Pick a chat id (`2r-` and four characters), `export IBLIS_CHAT=<id>`, and follow AGENTS.md: `grind.py --chat <id>`,
claim at most 7, `match.py --scratch` freely, the logged `match.py`, then `submit.py` or `release.py`. Each lane needs
its own chat id; lanes never touch each other's `work/<VA>/`.

## What the first lane found

- **The retail exe is profile-optimised (PGO).** With `/GL` + `/LTCG` the compiler folds `_tls_index` to 0, but only
  PGO reproduces the block layout of the inline magic-static init (the `jle` into a cold block). About 1,200 open
  functions start with that folded thread-local guard; 395 of them are one 96-byte type-id family
  (0x1406F5680 and its neighbours). None can match until the matcher can reproduce PGO layout, so a lane should skip
  them. Listing them in `tools/skip_list.txt`, or teaching the matcher PGO, is an owner decision.
- **Picking work.** Claiming from a list of open 60 to 220 byte functions that do not start with the TLS guard, and
  are outside the CRT range 0x141540000 to 0x1416B0000, gave a high hit rate (`claim.py --list <file>`).
- **Patterns that matched:** vtable pointers written through marked globals with volatile stores;
  `__declspec(align(16))` on its own line above the marked declaration (on the same line `match.py` reads `align` as
  the name); assign-then-return in `lower_bound` shapes to stop key CSE; reading fields into locals to get the
  original load-before-store order; and reusing the verified tree's names and prototypes (an arena's `Allocate`, a
  recorder's `Record`) or the logged match reports INCONSISTENT.
