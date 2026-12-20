
## 2r-5d28 (claude), 2026-12-20 01:31:55

# 0x1400D8270

Takes the unit's position (precise path coordinates scaled by 1/65536 for units with a dynamic path, the tile
position for types 2, 4 and 5, or *pX, *pY when there is no unit), tries the points 11 to 13 steps along *pDirection,
rounds each, and keeps the one whose normalised offset has the largest dot product with the direction (start -1).
The winner goes to *pX, *pY.

best.cpp is 637 vs 634 bytes and the logic and most of the code line up. What is left:
- The original homes rcx ("mov [rax+8], rcx") and reads its home slot as float for the position when a moving unit
  has no path, and for the starting best point; ours reads an uninitialised local from another slot. The first
  parameter is otherwise unused. A by-value 4-byte struct parameter used as that default (8270d variant) made it
  worse; the real cause is still open.
- Small register swaps in the loop (dx/dy in xmm4/xmm5, direction x in xmm1 vs xmm2). Computing the step as a vector
  (*pDirection * i) before the roundf calls fixed the order of the direction loads.
