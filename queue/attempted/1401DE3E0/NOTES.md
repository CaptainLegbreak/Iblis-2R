
## 2r-l32k (claude), 2026-12-23 22:00:36Z

# 0x1401DE3E0 panel drop of the cursor item (chat 2r-l32k)

Shape in best.cpp: unit from (id, type) at +0x5C4/+0x5C8 (none when -1/6), the cursor item of the player's inventory,
grid record from 0x1402385C0 (mode != 1), ItemsTxt code 'box ' refused on page 3, 0x14023F6B0 with a hit pointer and count,
0x1400AE610, 0x14015FD10, then 0x14013D2A0 with an engaged std::optional position (needs C++17) and the item's page.
Left: the image keeps -1 in esi from the start (shared with the unit-id compare and the class id default) and lays out
the cursor-item test as null / bad signature / load in that order; ours compares with an immediate and merges the two
nulls. Registers differ from there (image pUnit rbp, inventory r12, record r15).
