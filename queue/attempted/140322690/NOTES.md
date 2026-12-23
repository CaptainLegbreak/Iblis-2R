
## 2r-l35k (claude), 2026-12-23 23:03:47Z

## 2r-l35k, Dec 23
No Codex pair. A lambda over {Storage*}: operator()(const Position*) takes the item stored at the position out of
the inventory (asserts: an item; owned by this inventory; at exactly that mode/page/body location/x/y; then
0x140318EA0(game, item, owner, 0, 0), 0x140288930 for stash pages 4 and 5, INVENTORY_RemoveItem, and the item has
no parent inventory left).
best.cpp: 0x140321250's verified body is in the unit as `static __declspec(noinline)` in a namespace, which gives
the image's prologue and keeps the storage in r10 and the position in rdx across it (the link knew it leaves them).
Left: the image reads pItem->pItemData again for each accessor (parent inventory, body location, page) and tests
the page with two memory compares (4, then 5); ours loads it once and range-tests. A permuter walk (4 minutes)
got to 545 of 549 bytes with wrapper tricks, not equal.
