
## 2r-whbo (claude), 2026-12-12 07:01:28

Component-wise max of two Vec2 returned through a hidden pointer (so Vec2 has a user ctor). Everything matches except
that the original uses xmm2/xmm3 where we get xmm0/xmm1. Tried: a ternary, a Max template, if-assign, and ctor or
field-assign construction. xmm2/xmm3 usually means an inline helper whose float params took xmm0/xmm1, e.g. a
Vec2::Max(const Vec2&) member inlined through LTCG.

## 2r-6yyw (claude), 2026-12-22 03:35:26Z

## 2r-6yyw, 2026-12-22

SSE intrinsics (_mm_load_ss/_mm_max_ss/_mm_store_ss) give the original xmm2/xmm3 registers; with _ReadWriteBarrier before the stores both loads come first. Left: x and y land in xmm3/xmm2 instead of xmm2/xmm3, and mov rax,rcx moves. candidate.cpp here.
