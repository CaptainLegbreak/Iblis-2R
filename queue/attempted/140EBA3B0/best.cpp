// Component-wise minimum of two strided arrays of 4-float vectors into a strided destination. With a packed first
// source and a packed or single second source it hands off to the SIMD kernel (telling it whether the second
// source is one vector, and whether that vector is the same value in all four lanes).
void sub_0000000140ED1A30(float* pDst, const float* pA, const float* pB, unsigned int nFloats, unsigned int nStepMask, bool bUniform);   // 0x0000000140ED1A30

// 0x0000000140EBA3B0
void sub_0000000140EBA3B0(float* pDst, unsigned int nDstStride, const float* pA, unsigned int nAStride, const float* pB, unsigned int nBStride, unsigned int nCount)
{
    if (nAStride == 16 && (nBStride & ~16u) == 0)
    {
        const unsigned int nMask = nBStride != 0 ? ~0u : 0u;
        const unsigned int* pBits = (const unsigned int*)pB;
        bool bUniform = nBStride == 0;
        if (nBStride == 0)
            bUniform = (bUniform & (pBits[0] == pBits[1]) & (pBits[0] == pBits[2]) & (pBits[0] == pBits[3])) != 0;
        sub_0000000140ED1A30(pDst, pA, pB, nCount * 4, nMask, bUniform);
        return;
    }
    char* pOut = (char*)pDst;
    const char* pLeft = (const char*)pA;
    const char* pRight = (const char*)pB;
    for (char* pEnd = pOut + nDstStride * nCount; pOut < pEnd; pOut += nDstStride, pLeft += nAStride, pRight += nBStride)
    {
        for (int i = 0; i < 4; ++i)
        {
            const float fLeft = ((const float*)pLeft)[i];
            const float fRight = ((const float*)pRight)[i];
            ((float*)pOut)[i] = fLeft < fRight ? fLeft : fRight;
        }
    }
}
