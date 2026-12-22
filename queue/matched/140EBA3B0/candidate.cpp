#include <emmintrin.h>

// The packed form, over nCount floats: nStepB is -1 when pB is an array and 0 when it is one value, bUniform says that
// all of that value's components are the same.
void sub_0000000140ED1A30(float* pDest, const float* pA, const float* pB, unsigned int nCount, int nStepB, bool bUniform);   // 0x0000000140ED1A30

static __forceinline float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}

// Writes the smaller of each component of two streams of 4-float vectors, each with its own byte stride; pB's may be 0 for one
// value. Packed streams go to the packed form.
// 0x0000000140EBA3B0
void sub_0000000140EBA3B0(float* pDest, unsigned int nDestStride, const float* pA, unsigned int nStrideA, const float* pB,
                          unsigned int nStrideB, unsigned int nCount)
{
    if (nStrideA == sizeof(float) * 4 && (nStrideB == sizeof(float) * 4 || nStrideB == 0))
    {
        const unsigned int nStep = nStrideB ? 0xFFFFFFFF : 0;
        bool bUniform = nStrideB == 0;
        if (nStrideB == 0)
            for (int i = 0; i < 4 - 1; ++i)
                bUniform &= ((const int*)pB)[0] == ((const int*)pB)[i + 1];
        sub_0000000140ED1A30(pDest, pA, pB, nCount * 4, nStep, bUniform);
        return;
    }
    const float* pEnd = (const float*)((const char*)pDest + nDestStride * nCount);
    while (pDest < pEnd)
    {
        pDest[0] = Min(pA[0], pB[0]);
        pDest[1] = Min(pA[1], pB[1]);
        pDest[2] = Min(pA[2], pB[2]);
        pDest[3] = Min(pA[3], pB[3]);
        pA = (const float*)((const char*)pA + nStrideA);
        pB = (const float*)((const char*)pB + nStrideB);
        pDest = (float*)((char*)pDest + nDestStride);
    }
}
