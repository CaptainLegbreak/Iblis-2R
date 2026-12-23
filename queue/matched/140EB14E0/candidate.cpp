// Gathers one 32-bit value per index: pDst[i] = pSrc[pIndices[i]], up to pEnd.
// 0x0000000140EB14E0
void sub_0000000140EB14E0(const unsigned int* pSrc, unsigned int* pDst, unsigned int* pEnd, const unsigned int* pIndices)
{
    for (; pDst < pEnd; ++pDst)
    {
        const unsigned int nIndex = *pIndices++;
        *pDst = pSrc[nIndex];
    }
}
