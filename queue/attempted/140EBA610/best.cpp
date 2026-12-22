// Component-wise minimum of two streams of 3-int vectors; packed 12-byte inputs go to the contiguous version.
#include <emmintrin.h>
void sub_0000000140ED1D10(int* pOut, const int* pA, const int* pB, unsigned int nCount, int nBStep, bool bSplat);   // 0x0000000140ED1D10

inline int Min_140EBA610(const int* pA, const int* pB)
{
    __m128i b = _mm_cvtsi32_si128(*pB);
    __m128i a = _mm_cvtsi32_si128(*pA);
    __m128i m = _mm_cmpgt_epi32(b, a);
    return _mm_cvtsi128_si32(_mm_or_si128(_mm_and_si128(a, m), _mm_andnot_si128(m, b)));
}

// 0x0000000140EBA610
void sub_0000000140EBA610(int* pOut, unsigned int nOutStride, const int* pA, unsigned int nAStride, const int* pB, unsigned int nBStride, unsigned int nCount)
{
    if (nAStride == 12 && (nBStride == nAStride || nBStride == 0))
    {
        int nStep = nBStride ? -1 : 0;
        bool bSplat = nBStride == 0;
        if (!nBStride)
        {
            bSplat = pB[0] == pB[1] ? bSplat : false;
            bSplat &= pB[0] == pB[2];
        }
        sub_0000000140ED1D10(pOut, pA, pB, nCount * 3, nStep, bSplat);
        return;
    }
    char* pEnd = (char*)pOut + nOutStride * nCount;
    for (; (char*)pOut < pEnd; pOut = (int*)((char*)pOut + nOutStride))
    {
        pOut[0] = Min_140EBA610(&pA[0], &pB[0]);
        pOut[1] = Min_140EBA610(&pA[1], &pB[1]);
        pOut[2] = Min_140EBA610(&pA[2], &pB[2]);
        pB = (const int*)((const char*)pB + nBStride);
        pA = (const int*)((const char*)pA + nAStride);
    }
}
