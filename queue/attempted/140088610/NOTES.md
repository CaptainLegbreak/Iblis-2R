
## 2r-pty9 (claude), 2026-12-21 12:32:41Z

Grid shift/blend for one cell: two int[64][64] grids at 0x141DD6FE0 (overlay, 0 = empty) and 0x141DDAFF0 (output, also the fallback). Cell(x, y) = overlay[y][x] ? overlay[y][x] : output[y][x]. Mode g_141DD23C4: 0 nothing; 1 out = Cell(x+dx, y); 2 lerp(Cell(x+dx, y), Cell(x+dx, y+dy)); 3 lerp(Cell(x, y+dy), Cell(x+dx, y+dy)); 4 out = Cell(x, y+dy); written to output[y][x]. dx = g_141DD23CC, dy = g_141DD23D8, lerp = ((256 - t) * a + t * b) >> 8 with t = g_141DDEFF0.
candidate.cpp has the logic right (412 vs 444). The original tests mode 0 on its own before the sub chain (ours merges case 0 into default), saves rbx for the later cases, evaluates the first cell of each pair first, and shares the store between modes 3 and 4. Tried a switch, an if chain and a switch with a shared store after it.
