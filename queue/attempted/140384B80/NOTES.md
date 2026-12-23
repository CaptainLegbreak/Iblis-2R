
## 2r-l33k (claude), 2026-12-23 22:03:39Z

# 0x140384B80 PLRMODE_SendPlayerUpdates (chat 2r-l33k)

candidate.cpp has every call and inlined block of D2R's version: CLIENTS_GetPlayerFromClient with D2_ASSERT(pClient)
(the flag at +0x510, the unit lookup 0x1403772D0, clearing pPlayer at +0x2A8), the position block for flagEx 0x10000
(flags A/B from flagEx 0x40000000 and the used skill's txt byte +0x28 & 0x40, Y then X from the path at +0x38 with
the static-path types 2/4/5, the next-frame +0x50C = game frame + 15 when the unit is the client's player, then
0x14035A650 with its second argument dropped), the inventory pair 0x14035D760/0x14035D800 for flagEx 1, the mode
dispatch through the 16-byte table at 0x1419F0210, SendQueuedMessages 0x1403BB070, flags 0x400/0x100, the
knockback packet 0x0D built inline and sent through the sink at 0x141A04A30, gfx states 0x14029D4E0/0x1403B9E40,
the statlist flag 0x100 overlay 0x1403BA4B0, and the five 0x140254F10 reports (67, 68, 12, 0, 2) with pOther.
Left (16 bytes, 231 lines): the original threads the pPlayer null tests less: a null player goes from the position
block to the bSkipInventory test and gets its own SendQueuedMessages copy (three copies in all, ours two), and the
registers differ (pGame r15/bSkip ebp vs ours r12/r15, flag A in r9 vs r11, X in edx). Tried: nesting the
position and inventory tests differently, X/Y order, one walk.py run (no gain).
