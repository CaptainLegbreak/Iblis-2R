void sub_0000000140ED9A40(int* pBegin, int* pEnd, const int* pA, int nB, int nC, int nShift);   // 0x0000000140ED9A40

// Fills [pDst, pDst + nCount) with one value built from the four inputs (a high multiply with a sign correction,
// shifted and rounded toward zero), or hands the work to 0x140ED9A40 when bVector is set.
// 0x0000000140ED9B30
void sub_0000000140ED9B30(int* pDst, void* pUnused, unsigned int nCount, const int* pA, int bVector, const int* pB, const int* pC, const int* pShift)
{
    int* pEnd = pDst + nCount;
    if (bVector)
    {
        sub_0000000140ED9A40(pDst, pEnd, pA, *pB, *pC, *pShift);
        return;
    }
    for (int* p = pDst; p < pEnd; ++p)
    {
        long long nA = *pA;
        long long nC = *pC;
        int nB = *pB;
        int nHigh = (int)((unsigned long long)(nA * nC) >> 32);
        int nSignBLocal = nB >> 31;
    int& nSignB = nSignBLocal;
        int nSignCLocal = (int)nC >> 31;
    int& nSignC = nSignCLocal;
        int nValue = nHigh - (~nSignC & nSignB & (int)nA) + (~nSignB & nSignC & (int)nA);
        nValue >>= *pShift;
        *p = nValue + (int)((unsigned int)nValue >> 31);
    }
}
