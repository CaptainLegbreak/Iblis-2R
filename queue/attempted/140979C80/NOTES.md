
## 2r-8hy5 (claude), 2026-12-14 04:40:30

# 0x0000000140979C80 release notes
Copies a range of 32-byte {int key, 3-pointer vector} pairs into uninitialized storage (key copied, vector zeroed then sub_000000014057EA60(dest vector, source vector)), returns the end of the destination. Same shape as 140979C80, 140979D00 and 1409AC360.
candidate.cpp gives 113 vs 123 bytes. The logic, stores and call match; the loop's pointer bookkeeping does not. The original keeps the source as an offset from the destination (reads the key at [dest + (first - dest)]), keeps a separate pointer to the source vector, and compares (offset + dest) against last, using four saved registers (rbx, rbp, rsi, r14 for the zero). Ours walks first and dest directly with three. A for loop, a separate output pointer and an inline construct helper all give the same 113 bytes. This looks like loop induction-variable choice from LTCG/PGO.
