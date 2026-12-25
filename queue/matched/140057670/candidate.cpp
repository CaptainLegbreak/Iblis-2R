#include <emmintrin.h>

extern __m128i g_0000000141DCC930;   // 0x0000000141DCC930

// A dynamic initializer: four 32-bit numbers.
// 0x0000000140057670
void sub_0000000140057670()
{
    g_0000000141DCC930 = _mm_setr_epi32(0x38003800, 0x38003800, 0x38003800, 0x38003800);
}
