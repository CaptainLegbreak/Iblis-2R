
## 2r-7a4c (claude), 2026-12-22 10:31:14Z

# 0x140FA9DC0 notes

Ticks every timer in a bucketed map under its critical section (+0x08): for each node's timer (+0x30), run the
before-callbacks (+0x40), tick it (0x140FAA1B0) with g_141F64F2C, run the after-callbacks (+0x58).
candidate.cpp (iterator struct with index, count and table) gets the block layout; 207 vs 205 bytes.
Still different: register assignment throughout (the original reuses r15 for `this` and then the bucket table,
keeps the lock in rbx, the tick in r12, the node in rsi and moves the next node through rax).
Tried: open-coded loop, iterator struct, next node through a temporary, a lock pointer local.
