// A dynamic initializer: four 16-byte globals. It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC4C0;   // 0x0000000141DCC4C0
extern __m128 g_0000000141DCC4D0;   // 0x0000000141DCC4D0
extern __m128 g_0000000141DCC4E0;   // 0x0000000141DCC4E0
extern __m128 g_0000000141DCC4F0;   // 0x0000000141DCC4F0

// 0x0000000140056E20
void sub_0000000140056E20()
{
    const __m128 vMask = _mm_castsi128_ps(_mm_set1_epi32(-1));
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    _mm_store_ps((float*)&g_0000000141DCC4C0, vMask);
    _mm_store_ps((float*)&g_0000000141DCC4D0, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC4E0, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC4F0, vOnes);
}
