
## 2r-l40k (claude), 2026-12-23 22:52:13Z

# 0x140318EA0 D2GAME_ITEMS_UpdateTransferredProperties (lane 2r-l40k)
best.cpp has the full D2R body (909 against 908 bytes): state 7 check, the two timer-event scans into the item
(+0x3C of the item data, +0x12C of the item), the inlined event delete, set handling (0x140275840 and
ITEMS_SetBonusStatList), the left-hand weapon lookup for players, hirelings and flagged monsters, the stat list expire
(0x140252850), the dual-wield merge and the scroll/book quantity update (0x140318140). Left:
1. The original's frame is 0x48 with rsi/r14/rbp saved inside it at 0x30..0x40 and 16 unused bytes at 0x20; ours is
   0x28 and saves into home slots. Looks like two dropped stack arguments or a dead 16-byte local; no callee here is in
   build/ltcg_dropped_args.json. Six-parameter 0x140318140 or ITEMS_SetBonusStatList didn't fit.
2. `secondaryFlags >> 31` is `shr eax,31; test` in the original; ours turns it into a sign compare.
3. The item mode test `mode == 2 || mode == 0`: ours folds it to `test [mode], ~2`; the original compares twice.
