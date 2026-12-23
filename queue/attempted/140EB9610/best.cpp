#include <emmintrin.h>

void sub_0000000140ED1750(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount);   // 0x0000000140ED1750
void sub_0000000140ED16D0(int* pOut, unsigned int nOutStride, const int* pIn, unsigned int nInStride, unsigned int nCount);   // 0x0000000140ED16D0

static __forceinline __m128 NotZero(__m128 v, __m128i vZero)
{
    return _mm_xor_ps(_mm_castsi128_ps(_mm_set1_epi32(-1)), _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_castps_si128(v), vZero)));
}

static __forceinline void Any2(int* pOut, const int* pIn, unsigned int nCount)
{
    const __m128i vZero = _mm_castps_si128(_mm_setzero_ps());
    int* pEnd4 = pOut + nCount;
    int* pEnd = pEnd4;
    pEnd4 -= 4;
    while (pOut <= pEnd4)
    {
        const __m128 a = _mm_loadu_ps((const float*)pIn);
        _mm_storeu_ps((float*)pOut, NotZero(_mm_or_ps(_mm_shuffle_ps(a, *(const __m128*)(pIn + 4), 0xDD), _mm_shuffle_ps(a, *(const __m128*)(pIn + 4), 0x88)), vZero));
        pIn += 8;
        pOut += 4;
    }
    while (pOut < pEnd)
    {
        *pOut = -(int)((pIn[0] != 0) | (pIn[1] != 0));
        pIn += 2;
        ++pOut;
    }
}

static __forceinline void All2(int* pOut, const int* pIn, unsigned int nCount)
{
    const __m128i vZero = _mm_castps_si128(_mm_setzero_ps());
    int* pEnd4 = pOut + nCount;
    int* pEnd = pEnd4;
    pEnd4 -= 4;
    while (pOut <= pEnd4)
    {
        const __m128 a = _mm_loadu_ps((const float*)pIn);
        _mm_storeu_ps((float*)pOut, _mm_and_ps(NotZero(_mm_shuffle_ps(a, *(const __m128*)(pIn + 4), 0xDD), vZero), NotZero(_mm_shuffle_ps(a, *(const __m128*)(pIn + 4), 0x88), vZero)));
        pIn += 8;
        pOut += 4;
    }
    while (pOut < pEnd)
    {
        *pOut = -(int)((pIn[0] != 0) & (pIn[1] != 0));
        pIn += 2;
        ++pOut;
    }
}

// Runs one operation on a stream of two integers per element: 18 the absolute values, 19 the signs, 49 a mask for
// "both are not zero", 50 a mask for "one is not zero". The masks are only made for packed streams.
// 0x0000000140EB9610
void sub_0000000140EB9610(int nOperation, int* pOut, unsigned int nOutStride, unsigned int nCount, const int* pIn, unsigned int nInStride)
{
    switch (nOperation)
    {
    case 18:
        sub_0000000140ED16D0(pOut, nOutStride, pIn, nInStride, nCount);
        break;
    case 19:
        sub_0000000140ED1750(pOut, nOutStride, pIn, nInStride, nCount);
        break;
    case 49:
        if (nOutStride == 4 && nInStride == 8)
            All2(pOut, pIn, nCount);
        break;
    case 50:
        if (nOutStride == 4 && nInStride == 8)
            Any2(pOut, pIn, nCount);
        break;
    }
}
