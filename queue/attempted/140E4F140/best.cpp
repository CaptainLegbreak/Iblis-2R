#include <emmintrin.h>

extern const __m128 g_00000001415E6770;   // 0x00000001415E6770
extern const __m128 g_00000001415E67C0;   // 0x00000001415E67C0
extern const __m128 g_00000001415E67B0;   // 0x00000001415E67B0
extern const __m128 g_00000001415E6C40;   // 0x00000001415E6C40
extern const __m128 g_00000001415E6C30;   // 0x00000001415E6C30

// Two to the power of each lane: clamps to the range in the first table, splits off the floor, builds the exponent bits and multiplies by a cubic in the fraction.
inline __m128 Exp2_140E4F140(__m128 x, __m128 vRange, __m128 vPoly, __m128 vHalfRound, __m128 vRound)
{
    x = _mm_max_ps(_mm_min_ps(x, _mm_shuffle_ps(vRange, vRange, 0x55)), _mm_shuffle_ps(vRange, vRange, 0x00));
    __m128 t = _mm_add_ps(_mm_sub_ps(_mm_add_ps(x, vHalfRound), vRound), vHalfRound);
    __m128 vFloor = _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(x, t), _mm_set1_ps(-1.0f)), t);
    x = _mm_sub_ps(x, vFloor);
    __m128i vExponent = _mm_slli_epi32(_mm_add_epi32(_mm_cvttps_epi32(vFloor), _mm_castps_si128(_mm_shuffle_ps(vRange, vRange, 0xAA))), 23);
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 vHigh = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0xFF), x), _mm_shuffle_ps(vPoly, vPoly, 0xAA));
    __m128 vLow = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(vPoly, vPoly, 0x55), x), _mm_shuffle_ps(vPoly, vPoly, 0x00));
    return _mm_mul_ps(_mm_add_ps(_mm_mul_ps(vHigh, x2), vLow), _mm_castsi128_ps(vExponent));
}

// Writes e to the power of each input (scaled by log2 e, then two to the power); sixteen at a time when both arrays are aligned, then four, then one.
// 0x0000000140E4F140
void sub_0000000140E4F140(float* pOut, const float* pIn, unsigned int nCount)
{
    float* pEnd = pOut + nCount;
    if ((((unsigned char)(unsigned long long)pOut | (unsigned char)(unsigned long long)pIn) & 0xF) == 0)
    {
        while (pOut <= pEnd - 16)
        {
            __m128 vRange = g_00000001415E6770;
            __m128 vPoly = g_00000001415E67B0;
            __m128 vHalfRound = g_00000001415E6C30;
            __m128 vRound = g_00000001415E6C40;
            __m128 v0 = _mm_mul_ps(_mm_loadu_ps(pIn), g_00000001415E67C0);
            __m128 v1 = _mm_mul_ps(_mm_loadu_ps(pIn + 4), g_00000001415E67C0);
            __m128 v2 = _mm_mul_ps(_mm_loadu_ps(pIn + 8), g_00000001415E67C0);
            __m128 v3 = _mm_mul_ps(_mm_loadu_ps(pIn + 12), g_00000001415E67C0);
            v0 = Exp2_140E4F140(v0, vRange, vPoly, vHalfRound, vRound);
            v1 = Exp2_140E4F140(v1, vRange, vPoly, vHalfRound, vRound);
            v2 = Exp2_140E4F140(v2, vRange, vPoly, vHalfRound, vRound);
            v3 = Exp2_140E4F140(v3, vRange, vPoly, vHalfRound, vRound);
            _mm_storeu_ps(pOut, v0);
            _mm_storeu_ps(pOut + 4, v1);
            _mm_storeu_ps(pOut + 8, v2);
            _mm_storeu_ps(pOut + 12, v3);
            pOut += 16;
            pIn += 16;
        }
    }
    while (pOut <= pEnd - 4)
    {
        _mm_storeu_ps(pOut, Exp2_140E4F140(_mm_mul_ps(_mm_loadu_ps(pIn), g_00000001415E67C0), g_00000001415E6770, g_00000001415E67B0, g_00000001415E6C30, g_00000001415E6C40));
        pOut += 4;
        pIn += 4;
    }
    while (pOut < pEnd)
    {
        __m128 x = _mm_mul_ss(_mm_load_ss(pIn), g_00000001415E67C0);
        _mm_store_ss(pOut, Exp2_140E4F140(_mm_shuffle_ps(x, x, 0), g_00000001415E6770, g_00000001415E67B0, g_00000001415E6C30, g_00000001415E6C40));
        ++pOut;
        ++pIn;
    }
}
