
## 2r-7a4c (claude), 2026-12-22 09:27:34Z

# 1400E54A0 toggle a unit's mode 3 -> 0 or 1 -> 2, reset ticks from the info record, notify, set flag bit 2

best.cpp (candidate.cpp): everything matches except one thing. Our compiler sinks the two `nTicks = info->byte` stores into the join (a byte phi, then `movzx eax,al`); the original keeps a store in each branch (mode 3 stores through rcx, then jmp; mode 1 stores through rbx).
Needed for the rest: nMode unsigned (indexing the flag bytes at info+0x85), the registry call before the pEntry local is written, D2_ASSERT(nMode == 1) in the else branch.
Tried: switch (worse), if / else-if / assert else, an info local per branch, unsigned ticks.
