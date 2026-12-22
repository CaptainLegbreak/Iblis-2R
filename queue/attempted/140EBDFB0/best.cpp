#include <emmintrin.h>

extern const __m128 g_00000001416CE740;   // 0x00000001416CE740
extern const __m128 g_00000001416CE760;   // 0x00000001416CE760
extern const __m128 g_00000001416CE770;   // 0x00000001416CE770
extern const __m128 g_00000001416CEAB0;   // 0x00000001416CEAB0
extern const __m128 g_00000001416CEAC0;   // 0x00000001416CEAC0
extern const __m128 g_0000000141825AF0;   // 0x0000000141825AF0

// Two to the power of each lane: clamps to the range in the first table, splits off the floor, builds the exponent bits and multiplies by a cubic in the fraction.
inline __m128 Exp2_140EBDFB0(__m128 x, __m128 vRange, __m128 vPoly, __m128 vHalfRound, __m128 vRound)
{
    __m128 vMax = _mm_shuffle_ps(vRange, vRange, 0x55);
    __m128 vBias = _mm_shuffle_ps(vRange, vRange, 0xAA);
    __m128 vMin = _mm_shuffle_ps(vRange, vRange, 0x00);
    x = _mm_max_ps(_mm_min_ps(x, vMax), vMin);
    __m128 t = _mm_add_ps(_mm_sub_ps(_mm_add_ps(x, vHalfRound), vRound), vHalfRound);
    __m128 vFloor = _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(x, t), g_0000000141825AF0), t);
    x = _mm_sub_ps(x, vFloor);
    __m128i vExponent = _mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vFloor), _mm_castps_si128(vBias)), 23);
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 vHigh = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0xFF), x), _mm_shuffle_ps(vPoly, vPoly, 0xAA));
    __m128 vLow = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0x55), x), _mm_shuffle_ps(vPoly, vPoly, 0x00));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vHigh, x2), vLow), _mm_castsi128_ps(vExponent));
}

void sub_0000000140ED3410(float* pOut, const float* pIn, unsigned int nCount);   // 0x0000000140ED3410

// Writes e to the power of each input, both arrays strided in bytes.
// 0x0000000140EBDFB0
void sub_0000000140EBDFB0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    if (nOutStride == 4)
    {
        sub_0000000140ED3410(pOut, pIn, nCount);
        return;
    }
    char* pEnd = reinterpret_cast<char*>(pOut) + nOutStride * nCount;
    while (reinterpret_cast<char*>(pOut) < pEnd)
    {
        __m128 x = _mm_mul_ss(_mm_load_ss(pIn), g_00000001416CE760);
        _mm_store_ss(pOut, Exp2_140EBDFB0(_mm_shuffle_ps(x, x, 0), g_00000001416CE740, g_00000001416CE770, g_00000001416CEAC0, g_00000001416CEAB0));
        pIn = reinterpret_cast<const float*>(reinterpret_cast<const char*>(pIn) + nInStride);
        pOut = reinterpret_cast<float*>(reinterpret_cast<char*>(pOut) + nOutStride);
    }
}
