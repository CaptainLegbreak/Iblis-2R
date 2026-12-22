
## 2r-6yyw (claude), 2026-12-22 19:26:55Z

# 0x1406BC270 notes

Measures a 3x3 grid of sprite frames: clears three {width,height} pairs at 0x2AC, returns if the sprite holder at
0x88 is null, then for each of 9 cells (frame lists of 8 ints at 0x168, counts at 0x288) takes each frame's size
(the GetFrameSize body of 0x140663EB0, inlined: HD sprite's size or the SD frame's) and keeps the largest width per
column (aDims[col].nWidth) and largest height per row (aDims[row].nHeight), with `max` as cmp/cmovge.

candidate.cpp has the right logic, but our compiler unrolls the 3-column loop (944 bytes against 411). The image
keeps it as a loop: outer `cmp ebp,9; jl`, inner counter r15 from 3 down, the UI global (0x141EF6910) and the zero
for the float compare hoisted out of all loops. Tried int/unsigned/64-bit column counters, row/col loops with a
running index, `i / 3` with a column loop, a flat `i/3, i%3` loop (all unroll or worse). Likely a PGO size decision
(cold code); something that makes the column loop's trip count unknown to the compiler may keep it rolled.
