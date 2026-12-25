#include <emmintrin.h>

extern __m128i g_0000000141DCC960;   // 0x0000000141DCC960

// A dynamic initializer: four 32-bit numbers.
// 0x0000000140057630
void sub_0000000140057630()
{
    g_0000000141DCC960 = _mm_setr_epi32(0x3FF03FF, 0x3FF03FF, 0x3FF03FF, 0x3FF03FF);
}
