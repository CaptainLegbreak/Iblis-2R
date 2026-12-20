// The contiguous form, over nCount floats: nStepB is -1 when pB is an array and 0 when it is one value, bUniform
// says that value's two components are equal.
void sub_0000000140ED1A30(float* pDest, const float* pA, const float* pB, unsigned int nCount, int nStepB, bool bUniform);   // 0x0000000140ED1A30

inline float Min_140EB9DA0(float a, float b)
{
    return a < b ? a : b;
}

// pDest[i] = min(pA[i], pB[i]) for nCount pairs of floats, each array with its own byte stride (pB's may be 0).
// Packed pairs go to the contiguous routine.
// 0x0000000140EB9DA0
void sub_0000000140EB9DA0(float* pDest, unsigned int nDestStride, const float* pA, unsigned int nStrideA, const float* pB,
                          unsigned int nStrideB, unsigned int nCount)
{
    if (nStrideA == 8 && (nStrideB == 0 || nStrideB == 8))
    {
        bool bUniform;
        if (nStrideB == 0)
            bUniform = *(const int*)&pB[0] == *(const int*)&pB[1];
        sub_0000000140ED1A30(pDest, pA, pB, nCount * 2, nStrideB ? -1 : 0, bUniform);
        return;
    }
    char* pOut = (char*)pDest;
    char* pEnd = pOut + nDestStride * nCount;
    const char* pInA = (const char*)pA;
    const char* pInB = (const char*)pB;
    for (; pOut < pEnd; pOut += nDestStride, pInA += nStrideA, pInB += nStrideB)
    {
        ((float*)pOut)[0] = Min_140EB9DA0(((const float*)pInA)[0], ((const float*)pInB)[0]);
        ((float*)pOut)[1] = Min_140EB9DA0(((const float*)pInA)[1], ((const float*)pInB)[1]);
    }
}
