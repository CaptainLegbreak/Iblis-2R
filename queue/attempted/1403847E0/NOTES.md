
## 2r-l33k (claude), 2026-12-23 22:55:16Z

# 0x1403847E0 PLRMODE_EndAnimation (lane 2r-l33k)

D2R body written out (Codex's mode-19 tail is gone): D2_ASSERT(pUnit) first; modes 7/8/11 or a used skill whose
skills record (0x14006CD90 by pGame+0x106) has bit 4 at +0x26 run 0x140383C10 then 0x140383D30; mode 0 inlines the
start-dead steps (0x140380C40 with X/Y from the path by unit type and the room, flag 0x1000000 off at +0x128,
PLAYERPETS_RemoveAll, client flags 8/4 at +0xE, 0x140312DB0 + GetTickCount64 into game+0x5800, 0x140378920(17),
0x140377FF0, 0x140380B40, tail 0x1403790D0); mode 19 inlines 0x14026CB90(path, 0) behind an assert type != 5, then
D2_ASSERT(pGame), 0x14037FCD0(pGame, pUnit, 4, 0, 0), stat 183 = game+0x170 for modes 4/9/19 (and 13 with a used
skill whose txt flag 0x10 at +0x24 is set), tail 0x140383230(pGame, pUnit, 5, -1, 0). The function has a 5th
parameter: the original tail call writes the 5th argument into its own incoming slot.
Left: the original keeps the second switch's value in eax (copied from esi on each path), calls 0x14037FE90
without a tail call, and tail-calls 0x1403790D0; ours differs in those three places. 771 vs 783 bytes.
