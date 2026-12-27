// A dynamic initializer: four 16-byte globals. It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC340;   // 0x0000000141DCC340
extern __m128 g_0000000141DCC350;   // 0x0000000141DCC350
extern __m128 g_0000000141DCC360;   // 0x0000000141DCC360
extern __m128 g_0000000141DCC370;   // 0x0000000141DCC370

// 0x0000000140056E80
void sub_0000000140056E80()
{
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    const __m128 vMask = _mm_castsi128_ps(_mm_set1_epi32(-1));
    _mm_store_ps((float*)&g_0000000141DCC340, vMask);
    _mm_store_ps((float*)&g_0000000141DCC350, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC360, vMask);
    _mm_store_ps((float*)&g_0000000141DCC370, vOnes);
}
