// Gathers one 64-bit value per index: pDst[i] = pSrc[pIndices[i]], up to pEnd.
// 0x0000000140EB1510
void sub_0000000140EB1510(const unsigned long long* pSrc, unsigned long long* pDst, unsigned long long* pEnd, const unsigned int* pIndices)
{
    while (pDst < pEnd)
        *pDst++ = pSrc[*pIndices++];
}
