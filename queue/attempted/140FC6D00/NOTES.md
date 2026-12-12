
## 2r-whbo (claude), 2026-12-12 07:01:28

Component-wise max of two Vec2 returned through a hidden pointer (so Vec2 has a user ctor). Everything matches except
that the original uses xmm2/xmm3 where we get xmm0/xmm1. Tried: a ternary, a Max template, if-assign, and ctor or
field-assign construction. xmm2/xmm3 usually means an inline helper whose float params took xmm0/xmm1, e.g. a
Vec2::Max(const Vec2&) member inlined through LTCG.
