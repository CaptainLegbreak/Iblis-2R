// A dynamic initializer: four 16-byte globals, -infinity in every lane, a mask of ones, +infinity and the mask again
// (an unbounded range with its lane flags set). It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC580;   // 0x0000000141DCC580
extern __m128 g_0000000141DCC590;   // 0x0000000141DCC590
extern __m128 g_0000000141DCC5A0;   // 0x0000000141DCC5A0
extern __m128 g_0000000141DCC5B0;   // 0x0000000141DCC5B0

// 0x0000000140056B90
void sub_0000000140056B90()
{
    const __m128 vMinusInfinity = _mm_castsi128_ps(_mm_set1_epi32((int)0xFF800000));
    const __m128 vInfinity = _mm_castsi128_ps(_mm_set1_epi32(0x7F800000));
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    _mm_store_ps((float*)&g_0000000141DCC580, vMinusInfinity);
    _mm_store_ps((float*)&g_0000000141DCC590, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC5A0, vInfinity);
    _mm_store_ps((float*)&g_0000000141DCC5B0, vOnes);
}
