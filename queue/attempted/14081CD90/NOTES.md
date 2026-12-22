
## 2r-cl07 (claude), 2026-12-22 18:46:11Z

# 0x14081CD90 pool free (387 B)

Logic complete and the same size. 29 bytes differ, all in the inlined tree search: the original keeps the search node in r8, the block pointer in r9 and the result in rax (then `lea rbx,[rax-0x18]`); ours keeps the result in rbx through the loop and the node in rax.
Tried: loop order, `!Less` first, bool local, key-ref local, Find returning node or block, aggregate key init, a heterogeneous comparator (key vs address), early return on an empty tree. None moved the registers.
Layout: block = {free list +0, key {block, base} +8, rb hook +0x18, next +0x40, prev +0x48, nFree +0x50, size +0x54, units byte +0x58}; owner = {cache +0, unit +8, header +0x10, partial head +0x30}. The cache is the same type as Pool_1408210F0 in queue/matched/1408210F0.
