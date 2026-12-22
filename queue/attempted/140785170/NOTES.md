
## 2r-pty9 (claude), 2026-12-22 04:13:59Z

# 0x140785170

Pool of 64-byte slots with an index free list (data +0, used +8, capacity +0xC, high water +0x10, first free +0x14). When the free list is empty it grows by half (minimum 2) through the allocator hooks at 0x141EF8698/0x141EF86A0 (same helpers as matched 0x14076D490), clears and copies, chains the new slots, then pops the first free slot, stores its own index in it, bumps the used count and high water, and returns the index.

Best candidate (candidate.cpp) is 339 vs 342 with the same layout and calls. Remaining: register assignment (original: this in rbx, new data in rdi, old data in rsi; ours: this in rdi, new data in rsi) and the memset size, which the original sign-extends (movsxd r8, ebp) while ours knows the count is positive (mov r8d, ebp). A 64-bit loop counter (v1) and a separate-path form (v3) did not help.
