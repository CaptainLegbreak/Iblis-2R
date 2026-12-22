
## 2r-m2zg (claude), 2026-12-22 07:57:35Z

Shape is right (lock guard on +0x20, 14138BD70's Erase inlined on the map at +0x320, nKey by value). Only two registers
are swapped: the image has `this` in rbp and the shared -1 of the two xadds in r15; ours the other way round.
The allocator is one use of `this` short: any extra use (a redundant test of this, of the bucket pointer or of nBuckets)
gives the image's registers exactly, plus the extra test. Not found: a use that disappears after allocation. No effect:
_InterlockedDecrement, nested ifs or early returns, volatile reads, helpers per release step, key by value or reference.
