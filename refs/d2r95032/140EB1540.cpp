// Gathers one signed byte per index, widened to 32 bits: pDst[i] = pSrc[pIndices[i]], up to pEnd.
// 0x0000000140EB1540
void sub_0000000140EB1540(const signed char* pSrc, int* pDst, int* pEnd, const unsigned int* pIndices)
{
    for (; pDst < pEnd; ++pDst)
    {
        const unsigned int nIndex = *pIndices++;
        *pDst = pSrc[nIndex];
    }
}
