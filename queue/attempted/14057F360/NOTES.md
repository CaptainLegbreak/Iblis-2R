
## 2r-uct3 (claude), 2026-12-22 03:52:54Z

# 0x14057F360 — move-assign a 24-byte-element array (steal owned storage, else copy into own/inline storage)

Best source: candidate.cpp (334 bytes, same length; register assignment only).

- Array {pData; nCount; nCapacity:63; bNotOwned:1}; elements {int a,b,c,d; u64 e}, copied field by field.
- Owned source: read pData first, clear own flag, copy pData/count/capacity, then zero source pData/count/capacity
  (flag kept). Order pData, bNotOwned=0, count, capacity fixes the load order.
- Not-owned source: count = 0; n = last - first; allocate when n > capacity or not bNotOwned, via the allocator's
  raw vtable slot loaded first (Alloc(n*24, 16)); set bNotOwned = 0 BEFORE nCapacity = n to get the single store.
- Remaining: original keeps this in rsi, data in rdi, end in rbx, n in r14; ours this in rbx, data in r14, end in rdi,
  n in rsi. Tried operator= on the element, while loop, inlined Assign(first,last) helper, reference parameter.
- Family: register assignment.
