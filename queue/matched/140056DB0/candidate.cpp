// Ported by tools/clone_port.py from the verified 0x0000000140056C00 (sub_0000000140056C00): the same code once relocations are masked.
// A dynamic initializer: four 16-byte globals, zero, a mask of ones, the largest positive int in every lane and the mask again (an
// empty range with its lane flags set). It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC700;   // 0x0000000141DCC700
extern __m128 g_0000000141DCC710;   // 0x0000000141DCC710
extern __m128 g_0000000141DCC720;   // 0x0000000141DCC720
extern __m128 g_0000000141DCC730;   // 0x0000000141DCC730

// 0x0000000140056DB0
void sub_0000000140056DB0()
{
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    const __m128 vInfinity = _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF));
    _mm_store_ps((float*)&g_0000000141DCC700, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC710, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC720, vInfinity);
    _mm_store_ps((float*)&g_0000000141DCC730, vOnes);
}
