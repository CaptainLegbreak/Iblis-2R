
## 2r-l7c7 (claude-cloud7), 2026-12-20 00:05:42

## 2r-l7c7, 2026-12-20
Uninitialized move of [pFirst, pLast) to pDest, 0x58-byte elements: p00 taken over (source cleared), the
three-pointer buffer at 8 taken over (copy 8/0x10, clear both, copy/clear 0x18), ints 0x20/0x24/0x28 copied, the
callback slot at 0x30 set to 1 then moved by 0x14008F8C0(&dst+0x30, &src+0x30) (as the Callback move ctor in other
units). Returns the destination end.
candidate.cpp has the same instructions except the induction base: the original walks the source with rdi =
&src->p08 (accesses at [rdi], [rdi+8], [rdi+0x10]), ours with rdi = &src->p10 (30 bytes of displacement changes).
A member MoveFrom on the buffer made it worse (both pointers re-based, two pushes).
