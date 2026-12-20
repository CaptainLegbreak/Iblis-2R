
## 2r-8osc (claude), 2026-12-20 13:58:16

Writes entry nIndex of two tables of 40-bit big-endian values (5 bytes each, tables at +0x20 and +0x156A, 0x154A
apart = 1090 entries): stores nIndex at +8, the old values (second table first) at +0x10/+0x18, then mfence; state
(+0) = 2; mfence; writes the new values byte by byte (low byte last index first, first table then second); mfence;
state = 1; mfence. Paired exact with 93847 0x1411C2260 (no source there).
Logic is complete; ours is shorter (275 vs 338). The original computes the five byte offsets idx*5+0..4 into
separate registers (r11/r10/rbx/rdi/rsi, saving rbx/rsi/rdi/r14/r15) and indexes both tables with them; ours folds
the offsets into the addressing. Tried: 1D arrays with a pointer, [1090][5] arrays with loops, explicit
base[offset+k] helpers, one [2][5450] array. Probably a byte-array class whose operator[] or index type stops the folding.
