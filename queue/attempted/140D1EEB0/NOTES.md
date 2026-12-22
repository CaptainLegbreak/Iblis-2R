
## 2r-m19c (claude), 2026-12-22 18:27:51Z

# 0x140D1EEB0: emplace of an unsigned char keyed map whose value is a list (24 bytes, taken over by 0x140088280)
All blocks are right. Left: the original keeps both hash constants in r12 and r13 and the zero in r15, ours keeps the zero in r12 and loads the second
constant again; and the value's three zero stores go through rcx (the value's address). With `node->pNext = *link` ours has the constants right but
then no zero register. A use without code of `allocator` in the existing-key branch fixes the FindLink registers (best source).
