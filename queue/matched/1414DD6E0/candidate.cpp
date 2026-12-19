struct IntArray_1414D2B40
{
    int nUsed;                              // 0x00
    int nCount;                             // 0x04
    int nSign;                              // 0x08
    int* pData;                           // 0x10
};

int sub_00000001414D2B40(IntArray_1414D2B40* pValue, int nDigits);   // 0x00000001414D2B40

inline void Zero_1414DD6E0(IntArray_1414D2B40* pValue)
{
    pValue->nSign = 0;
    pValue->nUsed = 0;
    int* pDigit = pValue->pData;
    for (int i = 0; i < pValue->nCount; ++i)
        *pDigit++ = 0;
}

// libtommath mp_2expt with 28-bit digits: sets the number to 2^nBit; returns the grow error, or 0.
// 0x00000001414DD6E0
int sub_00000001414DD6E0(IntArray_1414D2B40* pValue, int nBit)
{
    int nResult;
    Zero_1414DD6E0(pValue);
    if ((nResult = sub_00000001414D2B40(pValue, nBit / 28 + 1)) != 0)
        return nResult;
    pValue->nUsed = nBit / 28 + 1;
    pValue->pData[nBit / 28] = 1 << (nBit % 28);
    return 0;
}
