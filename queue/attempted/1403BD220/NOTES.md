
## 2r-l36k (claude), 2026-12-24 08:14:21Z

# 0x1403BD220 notes (2r-l36k)

A player starts trading with a townsperson (pGame, pPlayer, pNpc). candidate.cpp has the whole flow: npc record by
class id (pGame+0x3838/0x3840, stride 0x78, __forceinline lookup with its D2_ASSERT(nNpc)), asserts on the player,
record +0x30 = 1 and +4 = npc id, the townspeople table row (b09 or b08 needed), mode 3 (player data +0x100) refills
the gamble inventory (+0x108) through 0x140392C20 and D2GAME_STORES_FillGamble; the record's +0x34/+0x35 refresh
(CountBound as in the matched 0x140375420), 0x1402AA2B0, npc flags 0x128 |= 1 (|= 2 for players), then 0x1403BD000
with 0x140375240's inventory (mode 3) or the record's +8.

Size is close (971 vs 963) but register roles are far off (214 lines): the original saves pGame and pPlayer in their
home slots and reuses rbp/r12 inside CountBound (restoring them after it), keeps -1 in r14 for both "id or -1"
reads, and holds the mode byte in three registers (r9, bl, dil). Tried separate mode copies and references to the
parameters, no change. Probably the same story as 0x1403BD000 (released earlier with notes).
