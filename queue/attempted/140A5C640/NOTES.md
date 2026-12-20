
## 2r-cz7q (claude), 2026-12-20 02:00:29

# 0x140A5C640 (bc vector<pointer> move-from) — chat 2r-cz7q

Not a constructor (the original returns nothing): a void member/free function that takes over the other vector's
storage when it owns it (clear the not-owned bit, copy the three words, zero the other's pointer/size/capacity keeping
its bit), else copies the range with an inline Assign(first, last): nSize = 0; if (n > capacity || !bNotOwned)
allocate n*8 (align 16, plain virtual call on 0x140BB4BD0's allocator, not a function-pointer local) and set the
capacity word; copy; nSize = n.

Equal except one register swap: the original keeps `this` in rsi and the range end in rdi (saving rsi at entry);
ours has them the other way round (58 bytes differ from +2, same length).
Tried: `bNotOwned = 0` before/after the pData store (after hoists the load and changes more), a Copy helper,
while-loop copy, pFirst/pLast locals in the caller (257 B), a free function with pThis/pOther.
