// Element-wise minimum of two arrays of signed 32-bit integers, four lanes at a time.
#include <emmintrin.h>

struct Block_140E4DA40
{
    __m128 aLanes[3];
};

static inline __m128i LoadEpi32(const int* pSource)
{
    return _mm_castps_si128(_mm_loadu_ps((const float*)pSource));
}

static inline __m128i MinEpi32(__m128i vA, __m128i vB)
{
    const __m128i vMask = _mm_cmpgt_epi32(vB, vA);
    return _mm_or_si128(_mm_and_si128(vMask, vA), _mm_andnot_si128(vMask, vB));
}

static inline __m128 MinPs(__m128 vA, __m128 vB)
{
    return _mm_castsi128_ps(MinEpi32(_mm_castps_si128(vA), _mm_castps_si128(vB)));
}

// 0x0000000140E4DA40
void sub_0000000140E4DA40(int* pDst, const int* pA, const int* pB, unsigned int nCount, unsigned int nFlags, bool bRepeatB)
{
    int* pEnd = pDst + nCount;
    const unsigned int nStepB = nFlags & 0x30;
    if (bRepeatB)
    {
        const __m128 vB = _mm_loadu_ps((const float*)pB);
        for (; pDst <= pEnd - 12; pDst += 12)
        {
            const Block_140E4DA40 tA = *(const Block_140E4DA40*)pA;
            pA += 12;
            Block_140E4DA40 tOut;
            tOut.aLanes[0] = MinPs(tA.aLanes[0], vB);
            tOut.aLanes[1] = MinPs(tA.aLanes[1], vB);
            tOut.aLanes[2] = MinPs(tA.aLanes[2], vB);
            *(Block_140E4DA40*)pDst = tOut;
        }
    }
    else
    {
        for (; pDst <= pEnd - 12; pDst += 12)
        {
            const Block_140E4DA40 tA = *(const Block_140E4DA40*)pA;
            pA += 12;
            const __m128* pOther = (const __m128*)pB;
            Block_140E4DA40 tOut;
            tOut.aLanes[0] = MinPs(tA.aLanes[0], pOther[0]);
            tOut.aLanes[1] = MinPs(tA.aLanes[1], pOther[1]);
            tOut.aLanes[2] = MinPs(tA.aLanes[2], pOther[2]);
            *(Block_140E4DA40*)pDst = tOut;
            pB = (const int*)((const char*)pB + nStepB);
        }
    }
    for (; pDst <= pEnd - 4; pDst += 4, pA += 4, pB += 4)
        _mm_storeu_si128((__m128i*)pDst, MinEpi32(LoadEpi32(pA), LoadEpi32(pB)));
    for (; pDst < pEnd; ++pDst, ++pA, ++pB)
        *pDst = _mm_cvtsi128_si32(MinEpi32(_mm_cvtsi32_si128(*pA), _mm_cvtsi32_si128(*pB)));
}
