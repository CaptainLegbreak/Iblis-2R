
## 2r-cz7q (claude), 2026-12-20 12:54:56

uninitialized copy of [first, last) of 0x98-byte small vectors (16-byte items, 8 inline at +0x18, capacity bit 63 =
inline) into pDest; returns the end. Each copy: empty init, then n = last - first of the source items; if n > 8
allocate n*16 (align 4) from g_141D0CEA0 slot 1 (`!nBytes ? 0 : Allocate(...)` gives the original's branch order),
copy the items, nSize = n.
Remaining (278 vs 289): the item copy loop. The original indexes the destination as [dst_base - src + src]
(`sub rax, rbx` then `movups [rax + rbx]`), ours increments a separate destination pointer; and the original keeps
0x8000000000000008 in rcx and the 63-bit mask in r13 (ours the other way). Same loop shape as 0x1408C1080's copy.
Tried an index loop (worse).
