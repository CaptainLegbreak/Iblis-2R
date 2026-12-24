
## 2r-l31k (claude), 2026-12-24 02:53:04Z

0x1400AE710: the client's equip (0x100) / unequip (0x200) message: looks up the item (type 4) and its owner, then
for 0x100 refreshes skills for body slots 4/5 (0x1400A65D0), sets or clears the item flag from the message, updates
the inventory (0x140241A00, 0x14023FBB0 for players), the item's stats (0x14020D2B0), the body grid (0x1400CB4A0),
graphics (0x1400CB3B0, its mode argument is dropped) and 0x14028B0E0; for 0x200 clears flag 0x100, calls 0x1400A71A0
and recomputes set bonuses (0x14022EB70 when the item's owner inventory is the owner's and its page is 3).
candidate.cpp: 479 vs 488 bytes, 29 diffs. Open: the original loads the item's +0xC (unit id) into r8d right after
the body-slot call and never uses it; it keeps the flag (the message's action value) and bSet in registers for the
flag update; and it tests the address `&itemData->pOwnerInventory` for null (a helper returning a pointer to the
field), which ours folds away. Passing the constant 0x100 as the flag gives bts/btr instead (worse).
