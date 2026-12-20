
## 2r-cz7q (claude), 2026-12-20 12:50:37

Move constructor of an int vector with a 300-int inline buffer (+0x18; capacity bit 63 = using it), allocator
g_141D0CEA0 slot 1 (align 4) for more than 300 ints. Same shape as the verified string move ctor 0x1407B9370.
Best source (bitfield capacity; pEnd = pOther + other.nSize, then nLength = pEnd - pOther, which gives the original's
shl/lea/sar) is close but:
- the original moves `this` to rsi first and zeroes with ecx; ours keeps rcx and later copies to rdi (push rdi vs
  push rsi, rbx home slot +0x18 vs +0x20);
- steal branch: the original stores the folded constant 0x12C (bNotOwned = 0) before pData; ours computes it with
  `and` after the pData store. Tried both orders of `pData = pOther; bNotOwned = 0;` and a plain u64 capacity with
  masks (same).
