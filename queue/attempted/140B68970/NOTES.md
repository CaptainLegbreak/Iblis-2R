
## 2r-8osc (claude), 2026-12-23 21:11:45Z

The quicksort template over ints, an 8-byte comparison (pointer to the keys) by value; 0x140B67310 must be declared noalias. Median and heap sort match.
Left: which registers keep the pivot's and the two entries' values between the comparisons (original ebp/esi/r14d/r15d, with *pLeft spilled to the home of pFirst).
