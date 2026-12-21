
## 2r-pty9 (claude), 2026-12-21 07:34:58Z

Placement check: for each cell of the rectangle (pRect: x, y, w, h) that is marked in the room's main grid (flag 2) or, when the room's second grid is enabled, in that grid (flag 1), the layer's main grid cell at (nX + j, nY + i) must have none of 0x3F0FF00 and must have flag 2, and none of the layer's extra grids (up to 4 at +0x28, count at +0x58) may have flag 1 there. Grids are {+0x08 enabled, +0x18 u64 cells, +0x20 int row offsets}; cell = cells[rowOff[y] + x].
candidate.cpp is the logic right, about 400 of 433 bytes. The original keeps an int outer counter for the room row (nY + i as an int add) and a separate 64-bit counter for the layer row, hoists the extra-grid count into the outer preheader, keeps w in a stack slot, and computes the second room grid index as (rect.x - nX) + (nX + j). Tried int and 64-bit loop counters and a hoisted grid count.
