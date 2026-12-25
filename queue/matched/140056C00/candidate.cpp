// A dynamic initializer: four 16-byte globals, zero, a mask of ones, +infinity in every lane and the mask again (an
// empty range with its lane flags set). It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC600;   // 0x0000000141DCC600
extern __m128 g_0000000141DCC610;   // 0x0000000141DCC610
extern __m128 g_0000000141DCC620;   // 0x0000000141DCC620
extern __m128 g_0000000141DCC630;   // 0x0000000141DCC630

// 0x0000000140056C00
void sub_0000000140056C00()
{
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    const __m128 vInfinity = _mm_castsi128_ps(_mm_set1_epi32(0x7F800000));
    _mm_store_ps((float*)&g_0000000141DCC600, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC610, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC620, vInfinity);
    _mm_store_ps((float*)&g_0000000141DCC630, vOnes);
}
