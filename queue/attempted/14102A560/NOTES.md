
## 2r-whbo (claude), 2026-12-12 06:15:06

Returns a Vec4 splat of a global float (`movss xmm0,[g]; mov rax,rcx; shufps xmm0,xmm0,0; movups [rcx],xmm0`).
Ours picks xmm1 instead of xmm0. Tried _mm_set1_ps (not inlined as declared here: becomes a call),
_mm_load_ss + _mm_shuffle_ps on a float[4] or an __m128 member, and an inline constructor taking float.
