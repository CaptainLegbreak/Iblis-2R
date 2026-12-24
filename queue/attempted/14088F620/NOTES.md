
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:02:27

# 0x14088F620: per-frame flush of a deferred release queue

Candidate (698 vs 719 bytes) has the right structure throughout: two pending pointer lists (+0x8 and +0x820, each data/size/capacity + 256 inline slots) drained up to 32 items total into the pool at +0x1070 (0x1409A32F0 for the first list, 0x1409A32E0 for the second), each erased with memmove; then frame bucket (nFrame+1)%nBuckets at +0x1040 released up to the same budget of 32 (global 0x141C1C470 slot 0x30, node's interface Release, Destroy(false) when the byte at +0x28 is set, unlink, allocator Free), the rest spliced into the next bucket; then the pool's own bucket freed with 0x1409A33C0.

Remaining difference is register allocation: retail keeps the running count in two registers (rdi counts, rbp holds a copy that is set each loop iteration and tested before the next section), ours keeps one. Tried a forceinline Drain helper taking and returning the count; no change. Likely the source has a separate per-loop counter or a different loop shape.
