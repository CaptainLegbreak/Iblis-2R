#include <emmintrin.h>
#include <math.h>

extern const __m128 g_00000001415E6BF0;   // 0x00000001415E6BF0
extern const __m128 g_00000001415E6C70;   // 0x00000001415E6C70
extern const __m128 g_00000001415E6C60;   // 0x00000001415E6C60

// Reciprocal square root estimate of the low lane refined by one Newton-Raphson step; zero and infinity skip the refinement term.
inline __m128 RSqrt1_140E4DFA0(__m128 v)
{
    __m128 y = _mm_rsqrt_ss(v);
    __m128 tVyy = _mm_mul_ss(_mm_mul_ss(v, y), y);
    __m128 tHalfY = _mm_mul_ss(y, _mm_set_ss(0.5f));
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(v, _mm_set_ss(INFINITY)), _mm_cmpneq_ss(v, _mm_setzero_ps()));
    __m128 r = _mm_sub_ss(_mm_set_ss(3.0f), _mm_and_ps(tMask, tVyy));
    return _mm_mul_ss(tHalfY, r);
}

// The same for four lanes, with the absolute-value mask, infinity and one half passed in.
inline __m128 RSqrtAbs4_140E4DFA0(__m128 v, __m128 vAbsMask, __m128 vInfinity, __m128 vHalf)
{
    v = _mm_and_ps(v, vAbsMask);
    __m128 y = _mm_rsqrt_ps(v);
    __m128 tMask = _mm_and_ps(_mm_cmpneq_ps(_mm_setzero_ps(), v), _mm_cmpneq_ps(v, vInfinity));
    __m128 tVyy = _mm_mul_ps(_mm_mul_ps(v, y), y);
    __m128 tHalfY = _mm_mul_ps(y, vHalf);
    __m128 r = _mm_sub_ps(_mm_set1_ps(3.0f), _mm_and_ps(tMask, tVyy));
    return _mm_mul_ps(r, tHalfY);
}

inline __m128 Abs1_140E4DFA0(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

// Writes the refined reciprocal square root of the absolute value of each input; sixteen at a time when both arrays are aligned, then four, then one.
// 0x0000000140E4DFA0
void sub_0000000140E4DFA0(float* pOut, const float* pIn, unsigned int nCount)
{
    float* pEnd = pOut + nCount;
    if ((((unsigned char)(unsigned long long)pOut | (unsigned char)(unsigned long long)pIn) & 0xF) == 0)
    {
        while (pOut <= pEnd - 16)
        {
            __m128 vAbsMask = g_00000001415E6BF0;
            __m128 vInfinity = g_00000001415E6C70;
            __m128 vHalf = g_00000001415E6C60;
            _mm_storeu_ps(pOut, RSqrtAbs4_140E4DFA0(_mm_loadu_ps(pIn), vAbsMask, vInfinity, vHalf));
            _mm_storeu_ps(pOut + 4, RSqrtAbs4_140E4DFA0(_mm_loadu_ps(pIn + 4), vAbsMask, vInfinity, vHalf));
            _mm_storeu_ps(pOut + 8, RSqrtAbs4_140E4DFA0(_mm_loadu_ps(pIn + 8), vAbsMask, vInfinity, vHalf));
            _mm_storeu_ps(pOut + 12, RSqrtAbs4_140E4DFA0(_mm_loadu_ps(pIn + 12), vAbsMask, vInfinity, vHalf));
            pOut += 16;
            pIn += 16;
        }
    }
    while (pOut <= pEnd - 4)
    {
        _mm_storeu_ps(pOut, RSqrtAbs4_140E4DFA0(_mm_loadu_ps(pIn), g_00000001415E6BF0, g_00000001415E6C70, g_00000001415E6C60));
        pOut += 4;
        pIn += 4;
    }
    while (pOut < pEnd)
    {
        _mm_store_ss(pOut, RSqrt1_140E4DFA0(Abs1_140E4DFA0(_mm_load_ss(pIn))));
        ++pOut;
        ++pIn;
    }
}
