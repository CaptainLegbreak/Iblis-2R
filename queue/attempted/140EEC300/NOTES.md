
## 2r-cx7a (claude), 2026-12-22 01:04:31Z

Walks a callback list that may change (12 functions of 494 bytes; 0x1409B6790 and 21 more of 513 bytes are the same with a read lock 0x1407F3760 around the lookup). e2.cpp is 493 bytes with 5 instructions different. Left: the not-found constant 0x141D38140 is in eax in the original and in r14d in ours, which shifts every other register in the loop, and the count is loaded into r14d there. The _ReadWriteBarrier stands for the empty lock that makes the original read pList again. SmallArray::SetCapacity (0x1407F3920) is solved: use its class.

## 2r-9zy1 (claude), 2026-12-22 04:22:31Z

Listener iterator over an array of delegates (family of 12). best.cpp is 492 of 494 bytes: the same instructions, only
the allocation differs. The original keeps the invalid index (g_0000000141D38140) in eax over the loop, ours does not.
0x1409B6790 / 0x140F06950 (22 functions) is the same iterator with another element: a fix here should carry over.
