
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:52:41

Array copy constructor: zero {pData, nCount, nCapacity}, reserve through sub_1407EFEA0, set nCount, then
placement-copy 0x18-byte elements. best.cpp (ac1) is 134 vs 124: ours counts down and re-tests the count before
the loop; the original reuses the zero register (ebx) as an up-counter, loads both source fields before the tests,
and saves all four registers in the prologue. Tried pointer-increment, do-while, member-bound and indexed loops.
