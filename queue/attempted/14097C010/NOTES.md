
## 2r-fr7q (claude), 2026-12-13 07:02:27

blz::function copy of a 128-byte, 16-byte-aligned capture at +0x10. Only difference left: the original loads
the capture with movaps (source trusted aligned) and stores with movups. Tried: whole-struct copy (alignas(16)
float[32], struct of 8 __m128), per-element __m128 copies, _mm_storeu_ps per element, member-function form
(this = source), placement-new copy (gives the reverse: movups load, movaps store, plus a null check).
