
## 2r-whbo (claude), 2026-12-12 07:27:22

Parked: Vec2 multiply-add into a hidden return slot (this * vScale + vAdd per component). The original computes both
components in scalar SSE and then packs them with `unpcklps xmm0,xmm1; movsd [rdx],xmm0`; our compiler stores the two
floats separately with movss. A ctor, an aggregate `{}`, a named local and member-wise assignment all give the two movss
stores. Looks like a store-combining pass our compile does not run (LTCG or a newer toolset).
