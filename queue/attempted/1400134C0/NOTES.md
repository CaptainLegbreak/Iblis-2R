
## 2r-ri6x (claude), 2026-12-12 22:17:32

8x8 byte-block fill with one 8-byte row: SSE2 `_mm_loadl_epi64` once, eight `_mm_storel_epi64` (movq) at
pDest + k*pitch. The intrinsics give the right instructions; only addressing/scheduling differs. The original
computes r8 = 3*pitch first, stores rows 0-3 off rcx, then `lea rcx,[rcx+rdx*4]` in place and rows 4-7 with
[rcx+r8]. Ours computes rax = rcx+4*pitch up front and uses [r8+rcx]. Tried a pitch*3 local (before and after the
load), operand order, a 2-pass and an 8-pass loop, a 4-row inline helper called twice.
