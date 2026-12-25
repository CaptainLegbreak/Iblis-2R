#include <emmintrin.h>

extern __m128i g_0000000141DCC940;   // 0x0000000141DCC940

// A dynamic initializer: four 32-bit numbers.
// 0x0000000140057690
void sub_0000000140057690()
{
    g_0000000141DCC940 = _mm_setr_epi32(0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF, 0x7FFFFFFF);
}
