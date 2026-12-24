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
3. **When the structure is right:** first `// iblis: std:c++17` (it finished 0x1404A3C70 and 0x1412B27C0), then a 45-second
   `contrib/permute/walk.py`, then `scripts/lp.py VA NAME FILE` (an empty loop at each statement, ten seconds), then give it back. Longer searches almost never paid.

## Near misses and their exact difference
From the last two batches:
- 0x140FFF6F0 (one instruction): `mov r8d, edi`, the size argument of the call to 0x140F39190, stands at the top of the second search loop; ours has it
  right before the call.
- 0x140274BF0 (right size and blocks): element count and capacity are in each other's register, rax and rcx.
- 0x1401725A0 (swap of two 0x80-byte entries): in the last assignment the two floats are copied one by one, ours copies 8 bytes at once. The first
  assignment does copy 8 bytes, so both come from one operator.
- 0x140C87FC0 (right size): the original picks the colour table's index twice, once for red and once for green and blue.
- 0x140307C20: rdx holds the class key and rcx the quest bit, ours r8 and rax, which costs rsi. Logic complete.

Older ones:
- 0x14128CBE0, 0x14128B320, 0x141288E20, 0x141288B40 (service creators): only rdi and r14 swapped, the source argument against the zero.
  0x141292A20 (64) and 0x14128A010 (43) got closer with the holder in a local; 0x14128AFF0, 0x141290B40, 0x14128DE60, 0x141289100, 0x14128F580,
  0x14128E230 did not. `scripts/bodyv.py` writes about 1,100 forms of that body.
- 0x1409C3C10 (register form), then 0x1409D8A30 and 0x1409D9DC0 follow.
- 0x140488EE0: two instructions a slot late. 0x140F5BB50: one store's place. 0x140852740: one lea's operand order. 0x14081F290 (EnTT),
  0x140F50150, 0x140100B40, 0x1408A1840: registers.
- FreeType 2.9.1: 0x14096BA90 (rsi and rdi), 0x140983B40 (two stores earlier), 0x14097D2C0 (1), 0x1409860F0 (2, index order), 0x140963D80 (22). 0x140985700,
  0x1409858B0, 0x1409850E0, 0x14099D130 and 0x14098E3E0 are equal but need 0x140985470, 0x140984E40, 0x14099CEF0 and 0x14098D670 first. 0x1409726A0
  needs 0x140966AE0. 0x1409907E0 needs the library's 56 KB glyph table.
- LibTomMath 1.1.0: 0x1414457E0 (3, index order), 0x14144E710, 0x1414430B0 and the big ones. jsoncpp 0.5.0: list in `scripts/jsoncpp/README.md`.
- stb_image 2.19: 0x140B7C7C0 (10). 0x140B74590 needs 0x140B73C50 arguments 4 and 6 (counted from 0) in the dropped-argument table, and is then still 18 bytes off.
- mDNSResponder client stub: 0x1413232A0 (would need a volatile read), 0x141324A10 (close).

## Rulings and open points
- 0x1405883E0 stays out. It is equal only with the count declared volatile, and a count may be volatile only where the image shows repeated loads of it, or
  std::atomic where a locked write to it is proven; std::atomic is not equal here.
- 0x1408C5230: its argument is in the table, but the tool leaves the instruction that feeds the removed store (57 bytes, not 52). Lane 15 left it open.
- 0x1407D18D0 and 0x14009C860 are equal; lane 14 submits them.
- 0x1413245F0 (recorded): its header says Apache 2.0. The file is thought to carry Apple's three-clause BSD text; Apple's site was out of reach, so this is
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
