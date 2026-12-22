
## 2r-cl07 (claude), 2026-12-22 19:17:38Z

# 0x141003510 write a scaled vector into every item (377 B)

Logic complete; ours is 362 bytes. One handle (>= 0): look the object up in the pool's pages (+0x1D8, [h >> 9][h & 0x1FF], slot kept only when non-null), read the __m128 at object[+0x48 + nOffset] + nIndex*16, scale it by the splatted float (5th argument) and pass its xyz to 0x140805AE0 with the item count. Otherwise walk the items by stride (size = stride ? stride*count : 12, stride re-read each step) with one handle per item from +0x18, re-reading only when the handle changes, and store xyz as movlps + movss.
nOffset and nIndex must be unsigned (the original zero-extends). Left: register allocation (the original loads the scale into xmm2 once at entry, keeps the last handle in eax and saves rsi only in the loop branch; the slot select is `cmove r8, rbx`).
