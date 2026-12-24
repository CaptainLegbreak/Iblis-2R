
## 2r-pty9 (claude), 2026-12-21 12:26:08Z

Dynamic tree AllocateNode (64-byte nodes: user data +0x20, next/parent +0x28, children +0x2C/+0x30 filled with 0x69F6BC7 on the free list, height +0x34). Grows the pool by half (at least 8) through the alloc/free hooks (g_141E09430/g_141E09438, as in queue/matched/1407116A0), copies, zero-fills the new tail, links the free list, then pops a node.
candidate.cpp is the best try: every instruction is equal except one scheduling detail. The original loads the alloc hook pointer (g_141E09430) before it compares and stores the new capacity; ours loads it after the capacity store. Needed for the rest: the capacity as Max(cap + cap / 2, 8) with a reference-taking Max, the hook helper with the vtable read into a local first. Tried a local capacity passed to the allocation too.
