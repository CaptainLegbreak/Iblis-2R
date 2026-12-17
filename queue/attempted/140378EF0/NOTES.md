
## 2r-7iaq (claude), 2026-12-16 21:36:23

# 0x140378EF0

For each player in pGame->pPlayerList[128] (+0x2230), calls pfnCallback(pGame, pPlayer, pArg) unless the player is
in state 7 or state 186: two inlined copies of D2MOO's STATES_CheckState (type 0/1/3 as a switch, tableIndex
+0x1BD asserted 1..3, g_aDataTables[v]->nFlagCount +0x2D0, stats +0x88, dwFlags +0x1C < 0, StatFlags +0xB30, the
mask table folded to a constant), then the next player (+0x158) behind an inlined D2_ASSERT(pPlayer).

best.cpp is 1 byte away: every instruction matches except one short jump. When the first check's type test fails,
the original jumps past the second check's `test rbx,rbx` (to +0xB4); ours lands on it (+0xAF), so the jne at
+0x6E has displacement 0x3F instead of 0x44. Tried: while vs for loop, early-return helper, `continue` form,
pointer walk (needed for the 32-bit counter), list pointer before the assert, `++ppList, ++i` order. Looks like
LTCG/PGO jump threading; a different helper shape (no null check in one copy) is the remaining idea.
