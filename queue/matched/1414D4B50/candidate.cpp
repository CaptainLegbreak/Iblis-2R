struct IntArray_1414D34A0
{
    int nCount;         // 0x00, used digits
    int nCapacity;      // 0x04, allocated digits
    int nExtra;         // 0x08, sign
    int* pData;         // 0x10
};

int sub_00000001414D34A0(IntArray_1414D34A0* pFrom, IntArray_1414D34A0* pTo);   // 0x00000001414D34A0
struct Words_1414D76E0
{
    int nUsed;                              // 0x00
    int nCapacity;                          // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int* pWords;                            // 0x10
};
void sub_00000001414D76E0(Words_1414D76E0* pThis, int nCount);   // 0x00000001414D76E0
int sub_00000001414DC1E0(IntArray_1414D34A0* pFrom, int nBits, IntArray_1414D34A0* pTo);   // 0x00000001414DC1E0

inline void Zero_1414D4B50(IntArray_1414D34A0* pValue)
{
    pValue->nExtra = 0;
    pValue->nCount = 0;
    int* pDigit = pValue->pData;
    for (int i = 0; i < pValue->nCapacity; ++i)
        *pDigit++ = 0;
}

inline void Clamp_1414D4B50(IntArray_1414D34A0* pValue)
{
    while (pValue->nCount > 0 && pValue->pData[pValue->nCount - 1] == 0)
        --pValue->nCount;
    if (pValue->nCount == 0)
        pValue->nExtra = 0;
}

// libtommath mp_div_2d with 28-bit digits: pQuot = pFrom / 2^nBits, pRem (optional) = pFrom mod 2^nBits.
// 0x00000001414D4B50
int sub_00000001414D4B50(IntArray_1414D34A0* pFrom, int nBits, IntArray_1414D34A0* pQuot, IntArray_1414D34A0* pRem)
{
    unsigned int D, r, rr;
    int x, nResult;
    if (nBits <= 0)
    {
        nResult = sub_00000001414D34A0(pFrom, pQuot);
        if (pRem != nullptr)
            Zero_1414D4B50(pRem);
        return nResult;
    }
    if ((nResult = sub_00000001414D34A0(pFrom, pQuot)) != 0)
        return nResult;
    if (pRem != nullptr)
    {
        if ((nResult = sub_00000001414DC1E0(pFrom, nBits, pRem)) != 0)
            return nResult;
    }
    if (nBits >= 28)
        sub_00000001414D76E0((Words_1414D76E0*)pQuot, nBits / 28);
    D = (unsigned int)(nBits % 28);
    if (D != 0)
    {
        unsigned int* tmpc;
        unsigned int mask = ((unsigned int)1 << D) - 1;
        unsigned int shift = 28 - D;
        tmpc = (unsigned int*)pQuot->pData + (pQuot->nCount - 1);
        r = 0;
        for (x = pQuot->nCount - 1; x >= 0; x--)
        {
            rr = *tmpc & mask;
            *tmpc = (*tmpc >> D) | (r << shift);
            --tmpc;
            r = rr;
        }
    }
    Clamp_1414D4B50(pQuot);
    return 0;
}
