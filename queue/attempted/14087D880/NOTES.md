
## 2r-5d28 (claude), 2026-12-12 21:58:38

Copies a 4x4 float matrix (64 bytes) from pSource+0x40 to (*ppTarget)+0x260 (arguments 2 and 4). The original loads
with movaps (aligned source) and stores with movups. Struct copy of an aligned type, per-row __m128 assignment
through an __unaligned pointer, hand-declared _mm_load_ps/_mm_storeu_ps with #pragma intrinsic, and a by-value
aligned source parameter all give movups loads (the last also hoists the target load and pairs the loads). Every
other byte matches with the per-row form: rows 0..3 loaded into xmm0/xmm1 alternately, target pointer read after the
first load. Untried: the source as an XMMATRIX-like class with a user constructor passed by const reference, or a
store helper taking `const __m128&`.
