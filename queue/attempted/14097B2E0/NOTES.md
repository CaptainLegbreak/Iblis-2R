
## 2r-c104 (claude), 2026-12-20 13:03:49

# 0x14097B2E0 (uninitialized copy of 0x20-byte entries {int id; array of ref-counted pointers}; returns dest end)

Needs `// iblis: std:c++17` (the allocator's virtual call loads its slot into r9 first only under C++17).
Element copy: id, array {0,0,0}, block from GetAllocator (0x140BB4BD0) slot 1 (count*8, 0x10), capacity word =
count & 0x7FFF..., pointers copied with `lock xadd +1` when non-null, then size. Outer loop must step dest first
(`++pDest, ++pFirst`).

candidate.cpp (offset-from-first destination, as 0x140C2AE00 needed) gets the whole inner loop and everything after
it right. Left: the count. Original loads nSize first (`r12 = [rbp+8]; rbx = [rbp]; shl r12,3; lea rsi,[rbx+r12];
sar r12,3`); ours `lea rsi,[rbx+rax*8]; mov r12,rsi; sub r12,rbx; sar`. The two-pointer loop form ('pFirst/pLast;
nCount = pLast - pFirst; pOut++') gives the shl/sar count but `lea rsi,[r12+rbx]` and a two-pointer inner loop.
Tried nSize-first locals, `&p[n]`, `n + p`, byte-count locals, a pFirstDest local, a template uninitialized-copy
helper for both loops.
