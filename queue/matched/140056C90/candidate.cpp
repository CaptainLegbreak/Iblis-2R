// A dynamic initializer: four 16-byte globals. It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC680;   // 0x0000000141DCC680
extern __m128 g_0000000141DCC690;   // 0x0000000141DCC690
extern __m128 g_0000000141DCC6A0;   // 0x0000000141DCC6A0
extern __m128 g_0000000141DCC6B0;   // 0x0000000141DCC6B0

// 0x0000000140056C90
void sub_0000000140056C90()
{
    const __m128i vMinusInfinity = _mm_set1_epi32(0xFF800000);
    const __m128i vZero = _mm_setzero_si128();
    _mm_store_ps((float*)&g_0000000141DCC680, _mm_and_ps(_mm_castsi128_ps(vMinusInfinity), _mm_castsi128_ps(vMinusInfinity)));
    _mm_store_ps((float*)&g_0000000141DCC690, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC6A0, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC6B0, _mm_setzero_ps());
}
