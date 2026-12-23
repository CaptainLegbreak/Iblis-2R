
## 2r-l38k (claude), 2026-12-23 22:23:53Z

# 0x140258560 DRLG_AllocLevel (D2R form of Codex 1.14d 0x00642AE0), 1009 B

candidate.cpp (988 bytes, C++17) has the D2R body: the level comes from the pool at 0x141E14F00 under the
SRW lock at 0x141E14F98, is cleared, gets its scrambled field (+0x20) and is then assigned a fresh level
through Strc_140258960::operator= (0x140258960, matched); then the D2R steps: drlg and level id, level and
drlg type from 0x1402A06A0, an assert on the drlg, the town flag, the seed (id + drlg start seed, 666), and
the three init cases inlined: maze (LvlMaze record searched in the version's data table, 0x1C-byte rows at
+0x18F8/+0x1900, assert when missing), preset (16-byte info from the global allocator, 0x1402A15D0, file
pick with the seed, -1 for no files) and outdoors (0x340 bytes, four grids). Maze and preset end with
0x140259330 (DRLG_SetLevelPositionAndSize); outdoors does not.

The scrambled field: `unsigned n = 0xA54C90A4; sub_140259590(&n); field = _rotr(_rotr(((n + 0x7843870B)
^ 0xDE7BACEB) + 0xBBC6BE23, 10), 7);` through a local, as the image does. Ours emits `sub 0x443941DD` where
the image has `add 0xBBC6BE23`.

What is left: the image builds the temporary level member by member (memsets of 0x24..0x1B4 and 0x1B8..0x260
and two xmm stores of 0x00..0x20), skipping the scrambled field and the 4 padding bytes at 0x1B4; ours
clears the whole temporary with one memset. That points to default member initializers on every field
(the first construction then keeps only the one memset because the zero stores after it are dead). Giving
every member `= {}` with an implicit constructor made the constructor an out-of-line call; with a
`__forceinline` constructor the whole layout changed (1262 bytes). Not solved.
