#include <emmintrin.h>

extern __m128i g_0000000141DCC920;   // 0x0000000141DCC920

// A dynamic initializer: four 32-bit numbers.
// 0x0000000140057610
void sub_0000000140057610()
{
    g_0000000141DCC920 = _mm_setr_epi32((int)0x80008000, (int)0x80008000, (int)0x80008000, (int)0x80008000);
}
