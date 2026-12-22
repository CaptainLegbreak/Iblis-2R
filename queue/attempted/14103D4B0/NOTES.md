
## 2r-cl07 (claude), 2026-12-22 05:11:11Z

# 0x14103D4B0 notes (2r-cl07, Dec 22)

SIMD AND of a list of 32-bit masks: the single stored mask when the list is not expanded, otherwise three accumulators over 48-byte steps and a masked tail from g_1416D1CF0, then a shuffle reduction. It is the same family as 0x14103D230 (OR of 64-bit masks) and the 7 other attempted members that use g_1416D1CF0. None is matched yet.

The family blocker is the result: the original stores the reduced vector to an aligned stack slot (movaps [rsp]) and reads 4 bytes back, while our compiler forwards it straight from the register (no frame). The other lanes already tried m128_u64/m128_u32 reads, a union, _mm_store_ps to an aligned array and a pointer cast.

I didn't start a source of my own. Port 0x14103D230's best.cpp (AND in place of OR, 32-bit lanes) once that blocker is solved.
