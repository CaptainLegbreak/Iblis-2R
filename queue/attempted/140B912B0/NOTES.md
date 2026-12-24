
## 2r-8hpw (claude), 2026-12-19 20:35:09

# 0x140B912B0 pool allocate (lock-free free list, grows a block under the pool's lock)

Layout: +0x10 free-list head and +0x20 block-list head (16-byte {top, tag} pairs, popped by 0x140B90500 and
pushed by 0x140B915F0), +0x30 CRITICAL_SECTION, +0x58 entries per block, +0x60 entry size, +0x68 alignment,
+0x70 flags (bit 0 zero the new block, bit 1 zero the returned entry). Block = malloc(align + 0x18 + stride*count + 8)
via 0x1414F7728, aligned up to 16 after an 8-byte back pointer to the allocation.

The candidate's instructions match one for one (47 bytes differ, all register numbers). Ours gives the pool r14,
the count rdi, the stride rbp and the size r15; the original uses r15, rsi, r14 and r12, and saves rbp at entry and
rdi in the slow path without using either (one more saved register than ours). Defining the push and pop as
static noinline with their verified bodies (best source) fixes r10 vs rax after the push but not the numbering.
Tried with no change: index loop, index*stride loop, while-assign pop, locals for &tFree/&tLock/&tBlocks in
either order, the grow part as a static inline helper (count passed in or read inside), a member function.
The 16-byte read must use an unaligned local (long long[2]) to give movups.
