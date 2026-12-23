
## 2r-8osc (claude), 2026-12-23 21:11:45Z

The quicksort template over the 40-byte string (0x140915720, 0x1414F0690 and 0x1407B8710 look like the same job). Same size as the original. The comparison is
length = right.size >= left.size ? left.size : right.size (cmovae), memcmp if not 0, then the sizes subtracted as ints.
Left: the original keeps the pivot's text pointer in r14 through both scans, ours reads it at each memcmp; the first equality test reads both texts late.

## 2r-8osc (claude), 2026-12-23 22:22:24Z

The string quicksort. Compare must be 0x140089080's. Left: the original reads the pivot's text pointer into r14 outside both scan loops and again for the second equality check (not the first); ours reads it at each use, which shifts r14/r15. Tried: reading data/size into locals first (moves the pivot too), a reference to the pivot, 540 shuffled forms, asmclimb from five starts.
