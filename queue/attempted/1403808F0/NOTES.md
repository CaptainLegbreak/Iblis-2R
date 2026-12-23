
## 2r-l33k (claude), 2026-12-23 22:49:32Z

# 0x1403808F0 PLRMODE_UpdateMovement (lane 2r-l33k)

D2R body (differs from Codex): GetTickCount64 (64-bit, signed compare against tick + 25); after the history update
only `if (nPathResult == 2 && pPlayer->mode != 19) 0x14037FE90(pGame, pPlayer, 1, 0, 0);` (the interact block is
gone); 0x140380740 (open, DrainRunStamina) takes (pGame, pPlayer). STATES_CheckState inline as a switch on unit type
0/1/3, state < tables->nStatesTxtRecordCount (+0x2D0), statlist flags < 0, mask at statlist+0xB30; the bool form
`if (... && (mask & bit)) return true;` gives the original's `test [rax+0xb30], 0x2000`.
Position history: playerdata+0x110 index byte, +0x118 int64 tick, +0x120 {int x, y}[20]; X/Y from
pDynamicPath (+0x38) words +2/+6.

Left: the original duplicates the UpdatePath + GetTickCount64 tail (one copy after StartMovement, one that re-tests
pPlayer) and saves rbx/rsi in home slots at entry; ours keeps one tail, saves rsi lazily, and swaps X/Y registers.
Tried: no `pPlayer &&` in the run check, nested ifs. 584 vs 585 compares are about 137 lines apart.
