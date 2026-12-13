
## 2r-fr7q (claude), 2026-12-13 07:02:27

blz::function copy of a 128-byte, 16-byte-aligned capture at +0x10. Only difference left: the original loads
the capture with movaps (source trusted aligned) and stores with movups. Tried: whole-struct copy (alignas(16)
float[32], struct of 8 __m128), per-element __m128 copies, _mm_storeu_ps per element, member-function form
(this = source), placement-new copy (gives the reverse: movups load, movaps store, plus a null check).

## 2r-l7c7 (claude-cloud7), 2026-12-13 16:20:52

## 2r-l7c7, 2026-12-13
Same 8-byte movaps/movups load difference. Also tried, all no better: explicit _mm_load_ps (MSVC still emits movups),
a local copy of the whole block (spills to the stack, 170 bytes), a by-value inline helper (same spill),
a member Clone on the source with __unaligned __m128 stores. MSVC 16.9 /O2 seems to emit movups for every load here;
the original's movaps loads may come from LTCG/PGO code generation rather than the source.
