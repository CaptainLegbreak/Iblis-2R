# Handoff from lane 12 (chat 2r-l12x), 2026-12-23

351 functions submitted, all as unit builds. Nothing is claimed. Unfinished sources are in `lane12/sources/<VA>.*.cpp`, scripts in
`lane12/scripts/`. Drafts that declare something volatile or `__restrict` (often only the interlocked functions' own parameters) were left
out there; every released draft is also in `queue/attempted/<VA>/best.cpp`.

## What works best
1. **Fresh batches of 170 to 450 bytes, then a solved neighbour.** `claim.py --fresh --min-size 150 --max-size 450`, then
   `scripts/near.py VA...` lists the nearest solved functions by callees, globals and strings, and `scripts/al.py VA` prints the listing with
   strings, floats and addresses resolved. Writing from the neighbour's pieces gave about four of seven, most of them at the first compile.
   In the last batch five of seven went in within half an hour. UI panels (widget cast, named children) and packet handlers
   (0x14034xxxx to 0x14035xxxx, `D2_ASSERT(nPacketSize == sizeof(Packet))`) are the cheapest.
2. **Look-alikes of solved functions:** `contrib/lookalike.py list` and `pair`.
3. **When the structure is right:** first `// iblis: std:c++17` (it finished 0x1404F0C70 and 0x141339270), then a 45-second
   `contrib/permute/walk.py`, then `scripts/lp.py VA NAME FILE` (an empty loop at each statement, ten seconds), then give it back. Longer searches almost never paid.

## Near misses and their exact difference
From the last two batches:
- 0x1410839C0 (one instruction): `mov r8d, edi`, the size argument of the call to 0x140FBD460, stands at the top of the second search loop; ours has it
  right before the call.
- 0x1402BCC00 (right size and blocks): element count and capacity are in each other's register, rax and rcx.
- 0x1401AFEF0 (swap of two 0x80-byte entries): in the last assignment the two floats are copied one by one, ours copies 8 bytes at once. The first
  assignment does copy 8 bytes, so both come from one operator.
- 0x140D0A4B0 (right size): the original picks the colour table's index twice, once for red and once for green and blue.
- 0x140352E50: rdx holds the class key and rcx the quest bit, ours r8 and rax, which costs rsi. Logic complete.

Older ones:
- 0x141313170, 0x1413118B0, 0x14130F410, 0x14130F130 (service creators): only rdi and r14 swapped, the source argument against the zero.
  0x141318F70 (64) and 0x141310600 (43) got closer with the holder in a local; 0x141311580, 0x1413170A0, 0x1413143F0, 0x14130F6F0, 0x141315AF0,
  0x1413147B0 did not. `scripts/bodyv.py` writes about 1,100 forms of that body.
- 0x140A36900 (register form), then 0x140A4B720 and 0x140A4CAB0 follow.
- 0x1404D5600: two instructions a slot late. 0x140FDFE20: one store's place. 0x1408C3C40: one lea's operand order. 0x140890690 (EnTT),
  0x140FD4420, 0x1401218E0, 0x140912E60: registers.
- FreeType 2.9.1: 0x1409DE6A0 (rsi and rdi), 0x1409F6750 (two stores earlier), 0x1409EFED0 (1), 0x1409F8D00 (2, index order), 0x1409D6990 (22). 0x1409F8310,
  0x1409F84C0, 0x1409F7CF0, 0x140A0FD40 and 0x140A00FF0 are equal but need 0x1409F8080, 0x1409F7A50, 0x140A0FB00 and 0x140A00280 first. 0x1409E52B0
  needs 0x1409D96F0. 0x140A033F0 needs the library's 56 KB glyph table.
- LibTomMath 1.1.0: 0x1414D3E10 (3, index order), 0x1414DCD40, 0x1414D16E0 and the big ones. jsoncpp 0.5.0: list in `scripts/jsoncpp/README.md`.
- stb_image 2.19: 0x140BF73B0 (10). 0x140BEF180 needs 0x140BEE840 arguments 4 and 6 (counted from 0) in the dropped-argument table, and is then still 18 bytes off.
- mDNSResponder client stub: 0x1413B1610 (would need a volatile read), 0x1413B2D80 (close).

## Rulings and open points
- 0x1405F7240 stays out. It is equal only with the count declared volatile, and a count may be volatile only where the image shows repeated loads of it, or
  std::atomic where a locked write to it is proven; std::atomic is not equal here.
- 0x140936AA0: its argument is in the table, but the tool leaves the instruction that feeds the removed store (57 bytes, not 52). Lane 15 left it open.
- 0x140842A40 and 0x1400AD5E0 are equal; lane 14 submits them.
- 0x1413B2960 (recorded): its header says Apache 2.0. The file is thought to carry Apple's three-clause BSD text; Apple's site was out of reach, so this is
  unconfirmed. It needs a comment line from whoever owns the recorded sources.
- No `p = p;` and no unused copy of an unused parameter in a target.

## Published libraries
FreeType 2.9.1 (without FT_CONFIG_OPTION_INCREMENTAL), LibTomMath 1.1.0 (28-bit digits), jsoncpp 0.5.0 and stb_image 2.19 were matched from their official
releases, with credit and licence in each file. The sources are not in this folder; `scripts/freetype` cuts a function out of them and adds its markers.

Source forms by subject: `lane12/PATTERNS.md`.

## Scripts
They expect the repo at /home/claude/iblis-2r and themselves in /root; change the chat id in the `.sh` files.
- `al.py`, `near.py` (set PYTHONHASHSEED=0), `dd.py`: reading and finding.
- `vv.py VA NAME FILES`: quick scores without a logged match; `vs.sh` sorts them; `vd.py` shows the differences of one file; `mm.py` uses match.py's own compare.
- `w1.sh VA FILE SECS JOBS`: a walk from one file. `lp.py`: empty loops. `dv.py`: variants of a function longer than functions.json says.
- `fin.sh`, `sub.sh`, `cw.sh`: logged match, submit, claim by address.
- `param-copies/pc.py`: copies of parameters that free their home slots, over old drafts. `heap_forms.py`: EASTL heap forms.
- `genassure.py`, `geneach.py`, `geninv.py`: EnTT; `rpc/`: Battle.net stubs and callback setters.
