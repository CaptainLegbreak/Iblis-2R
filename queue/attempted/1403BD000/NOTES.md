
## 2r-l36k (claude), 2026-12-24 03:15:32Z

# 0x1403BD000 notes (2r-l36k)

(pPlayer, pInventory): for each item of the inventory (first item, then next through the item's extra data at
ItemData+0xA0), sets dwFlagEx (+0x128) bit 4, calls 0x1403923A0(pPlayer->+0xD8 after D2_ASSERT(pPlayer), pPlayer,
pItem, bHasItems, 0, nMode (+0xC), nBodyLoc (ItemData+0x55, default 0xFF), nInvPage (ItemData+0x54, default 0),
position from 0x14027E790), then clears bit 4. bHasItems: items.txt record (0x14025BCE0) byte +0x147 set, and the
item's own inventory (0x14027D6D0) valid with a count at +0x4C above 0.

candidate.cpp has all of it (about 117 differing lines). The original threads the null and wrong-type item paths
differently (IsItem as a cmov, the next item computed before the flag, the two ItemData bytes read on one path with
two loads of ItemData) and spills pPlayer to its home slot to reuse rbp. Argument order in one call expression or as
locals gives the same code here; walk.py 300 s reached 105 only with refused helpers.
