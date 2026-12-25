#include <emmintrin.h>

extern __m128i g_0000000141DCC970;   // 0x0000000141DCC970

// A dynamic initializer: four 32-bit numbers.
// 0x0000000140057650
void sub_0000000140057650()
{
    g_0000000141DCC970 = _mm_setr_epi32(0x7C007C00, 0x7C007C00, 0x7C007C00, 0x7C007C00);
}
