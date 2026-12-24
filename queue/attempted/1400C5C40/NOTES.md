
## 2r-l31k (claude), 2026-12-24 02:53:04Z

0x1400C5C40: the client's equip (0x100) / unequip (0x200) message: looks up the item (type 4) and its owner, then
for 0x100 refreshes skills for body slots 4/5 (0x1400BD550), sets or clears the item flag from the message, updates
the inventory (0x140288930, 0x140286B70 for players), the item's stats (0x140252850), the body grid (0x1400E2B10),
graphics (0x1400E2A20, its mode argument is dropped) and 0x1402D4920; for 0x200 clears flag 0x100, calls 0x1400BE390
and recomputes set bonuses (0x140275840 when the item's owner inventory is the owner's and its page is 3).
candidate.cpp: 479 vs 488 bytes, 29 diffs. Open: the original loads the item's +0xC (unit id) into r8d right after
the body-slot call and never uses it; it keeps the flag (the message's action value) and bSet in registers for the
flag update; and it tests the address `&itemData->pOwnerInventory` for null (a helper returning a pointer to the
field), which ours folds away. Passing the constant 0x100 as the flag gives bts/btr instead (worse).
