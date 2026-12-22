#include <emmintrin.h>

struct SelectArgs_0000000140ED6D00
{
    void* pDst;   // 0x00
    unsigned int nDstStride;   // 0x08
    unsigned int nCount;   // 0x0C
    const void* pA;   // 0x10
    unsigned int nStrideA;   // 0x18
    const void* pB;   // 0x20
    unsigned int nStrideB;   // 0x28
    const void* pMask;   // 0x30
    unsigned int nStrideMask;   // 0x38
};

#define SEL (~*(const unsigned int*)pMask & *(const unsigned int*)pA) | (*(const unsigned int*)pMask & *(const unsigned int*)pB)
// Picks between two streams of 32-bit values by a stream of masks: a where the mask bit is clear, b where it is set.
// A stride of zero repeats the one value.
// 0x0000000140ED6D00
void sub_0000000140ED6D00(const SelectArgs_0000000140ED6D00* pArgs)
{
    unsigned int nCount = pArgs->nCount;
    unsigned char* pDst = (unsigned char*)pArgs->pDst;
    unsigned int nDstStride = pArgs->nDstStride;
    const unsigned char* pA = (const unsigned char*)pArgs->pA;
    const unsigned char* pB = (const unsigned char*)pArgs->pB;
    const unsigned char* pMask = (const unsigned char*)pArgs->pMask;
    unsigned int nStrideA = pArgs->nStrideA;
    unsigned int nStrideB = pArgs->nStrideB;
    const unsigned int nMaskValue = pArgs->nStrideMask;
    const unsigned int& nMaskStride = nMaskValue;   // non-original: the reference decides the registers of the four strides
    if ((nDstStride | nStrideA | nStrideB | nMaskStride) == 4)
    {
        __declspec(align(32)) struct { __m128i a, b, m; } t;
        if (nStrideA == 0)
        {
            t.a = _mm_set1_epi32(*(const int*)pA);
            pA = (const unsigned char*)&t.a;
        }
        if (nStrideB == 0)
        {
            t.b = _mm_set1_epi32(*(const int*)pB);
            pB = (const unsigned char*)&t.b;
        }
        if (nMaskStride == 0)
        {
            t.m = _mm_set1_epi32(*(const int*)pMask);
            pMask = (const unsigned char*)&t.m;
        }
        unsigned char* pEnd = pDst + nCount * 4;
        while (pDst <= pEnd - 16)
        {
            __m128 m = _mm_loadu_ps((const float*)pMask);
            __m128 n = _mm_loadu_ps((const float*)pMask);
            __m128 r = _mm_or_ps(_mm_andnot_ps(n, _mm_load_ps((const float*)pA)), _mm_and_ps(m, _mm_load_ps((const float*)pB)));
            _mm_storeu_ps((float*)pDst, r);
            pDst += 16;
            pA += nStrideA * 4;
            pB += nStrideB * 4;
            pMask += nMaskStride * 4;
        }
        while (pDst < pEnd)
        {
            *(unsigned int*)pDst = SEL;
            pDst += 4;
            pA += nStrideA;
            pB += nStrideB;
            pMask += nMaskStride;
        }
    }
    else
    {
        unsigned char* pEnd = pDst + nCount * nDstStride;
        while (pDst < pEnd)
        {
            *(unsigned int*)pDst = SEL;
            pDst += nDstStride;
            pA += nStrideA;
            pB += nStrideB;
            pMask += nMaskStride;
        }
    }
}

