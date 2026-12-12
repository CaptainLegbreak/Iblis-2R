Seven neighbouring initializers (0x140056CD0-0x140056F50) fill a 64-byte global with four splatted SIMD constants
(`movdqa` loads, `movaps` stores). What matched: the global is a struct of two `{__m128, __m128}` pairs, each pair
built by an inline by-value maker and the two passed to an outer by-value maker.
- Direct member assignment stores with `movdqa` (1 byte longer per store).
- One flat maker with four `__m128` parameters matches when the fourth value is not zero; otherwise xmm1/xmm2 swap.
- A zero from `_mm_set1_epi32(0)` fixes the registers but turns the first store back into `movdqa`.
