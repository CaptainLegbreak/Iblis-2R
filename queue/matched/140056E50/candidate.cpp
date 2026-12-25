// Ported by tools/clone_port.py from the verified 0x0000000140056C00 (sub_0000000140056C00): the same code once relocations are masked.
// A dynamic initializer: four 16-byte globals, zero, a mask of ones, all bits set in every lane and the mask again (an
// empty range with its lane flags set). It stands for the compiler-made initializer of those globals.
#include <emmintrin.h>

extern __m128 g_0000000141DCC480;   // 0x0000000141DCC480
extern __m128 g_0000000141DCC490;   // 0x0000000141DCC490
extern __m128 g_0000000141DCC4A0;   // 0x0000000141DCC4A0
extern __m128 g_0000000141DCC4B0;   // 0x0000000141DCC4B0

// 0x0000000140056E50
void sub_0000000140056E50()
{
    const __m128 vOnes = _mm_castsi128_ps(_mm_set1_epi32(1));
    const __m128 vInfinity = _mm_castsi128_ps(_mm_set1_epi32(-1));
    _mm_store_ps((float*)&g_0000000141DCC480, _mm_setzero_ps());
    _mm_store_ps((float*)&g_0000000141DCC490, vOnes);
    _mm_store_ps((float*)&g_0000000141DCC4A0, vInfinity);
    _mm_store_ps((float*)&g_0000000141DCC4B0, vOnes);
}
