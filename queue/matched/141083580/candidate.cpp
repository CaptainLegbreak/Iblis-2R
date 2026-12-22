#include <emmintrin.h>

extern const __m128 g_00000001416CEA70;   // 0x00000001416CEA70
extern float g_0000000142068548;   // 0x0000000142068548

// A strided stream of quaternions.
struct QuatStream_141083580
{
    const char* pData;                      // 0x00
    char pad08[4];
    int nStride;                            // 0x0C
};

inline __m128 Dot4_141083580(__m128 a, __m128 b)
{
    __m128 m = _mm_mul_ps(a, b);
    __m128 s = _mm_add_ps(_mm_movehl_ps(m, m), m);
    return _mm_add_ss(s, _mm_shuffle_ps(s, s, 0x55));
}

// Normalised lerp of each indexed pair: the first quaternion is flipped onto the second's hemisphere, blended towards
// it by the weight, and the result normalised with a refined reciprocal square root (zero and infinity give zero).
// 0x0000000141083580
bool sub_0000000141083580(__m128* pOut, const QuatStream_141083580* pFrom, const QuatStream_141083580* pTo, unsigned int nCount,
                          const unsigned int* pIndices, const float* pWeights)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        unsigned int nIndex = pIndices[i];
        __m128 a = _mm_loadu_ps((const float*)(pFrom->pData + (unsigned int)(nIndex * pFrom->nStride)));
        __m128 b = _mm_loadu_ps((const float*)(pTo->pData + (unsigned int)(nIndex * pTo->nStride)));
        __m128 tDot = Dot4_141083580(b, a);
        __m128 tSign = _mm_and_ps(_mm_castsi128_ps(_mm_srai_epi32(_mm_castps_si128(_mm_shuffle_ps(tDot, tDot, 0)), 31)),
                                  g_00000001416CEA70);
        __m128 tWeight = _mm_set1_ps(pWeights[i]);
        __m128 tStart = _mm_xor_ps(tSign, a);
        __m128 r = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(b, tStart), tWeight), tStart);

        __m128 tLength = Dot4_141083580(r, r);
        __m128 tEst = _mm_rsqrt_ss(tLength);
        __m128 tMask = _mm_and_ps(_mm_cmpneq_ss(tLength, _mm_load_ss(&g_0000000142068548)), _mm_cmpneq_ss(tLength, _mm_setzero_ps()));
        __m128 tCheck = _mm_and_ps(tMask, _mm_mul_ss(_mm_mul_ss(tLength, tEst), tEst));
        __m128 tInv = _mm_mul_ss(_mm_mul_ss(tEst, _mm_set_ss(0.5f)), _mm_sub_ss(_mm_set_ss(3.0f), tCheck));
        _mm_storeu_ps((float*)&pOut[i], _mm_mul_ps(_mm_shuffle_ps(tInv, tInv, 0), r));
    }
    return true;
}
