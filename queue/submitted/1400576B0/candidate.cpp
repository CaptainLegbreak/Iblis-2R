#include <emmintrin.h>

extern __m128i g_0000000141DCC950;   // 0x0000000141DCC950

// A dynamic initializer: four 32-bit numbers.
// 0x00000001400576B0
void sub_00000001400576B0()
{
    g_0000000141DCC950 = _mm_setr_epi32(0x1C000, 0x1C000, 0x1C000, 0x1C000);
}
