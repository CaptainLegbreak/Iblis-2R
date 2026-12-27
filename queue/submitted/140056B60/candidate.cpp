// A dynamic initializer: four 16-byte globals. It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC400;   // 0x0000000141DCC400
extern __m128 g_0000000141DCC410;   // 0x0000000141DCC410
extern __m128 g_0000000141DCC420;   // 0x0000000141DCC420
extern __m128 g_0000000141DCC430;   // 0x0000000141DCC430

// 0x0000000140056B60
void sub_0000000140056B60()
{
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    _mm_store_ps((float*)&g_0000000141DCC400, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC410, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC420, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC430, vOnes);
}
