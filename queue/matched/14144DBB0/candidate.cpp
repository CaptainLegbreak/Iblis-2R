struct IntArray_141444E70
{
    int nCount;         // 0x00, used digits
    int nCapacity;      // 0x04, allocated digits
    int nExtra;         // 0x08, sign
    int* pData;         // 0x10
};

int sub_0000000141444E70(IntArray_141444E70* pFrom, IntArray_141444E70* pTo);   // 0x0000000141444E70

inline void Zero_14144DBB0(IntArray_141444E70* pValue)
{
    pValue->nExtra = 0;
    pValue->nCount = 0;
    int* pDigit = pValue->pData;
    for (int i = 0; i < pValue->nCapacity; ++i)
        *pDigit++ = 0;
}

inline void Clamp_14144DBB0(IntArray_141444E70* pValue)
{
    while (pValue->nCount > 0 && pValue->pData[pValue->nCount - 1] == 0)
        --pValue->nCount;
    if (pValue->nCount == 0)
        pValue->nExtra = 0;
}

// libtommath mp_mod_2d with 28-bit digits: pTo = pFrom mod 2^nBits; returns the copy's error, or 0.
// 0x000000014144DBB0
int sub_000000014144DBB0(IntArray_141444E70* pFrom, int nBits, IntArray_141444E70* pTo)
{
    int x, nResult;
    if (nBits <= 0)
    {
        Zero_14144DBB0(pTo);
        return 0;
    }
    if (nBits >= pFrom->nCount * 28)
    {
        nResult = sub_0000000141444E70(pFrom, pTo);
        return nResult;
    }
    if ((nResult = sub_0000000141444E70(pFrom, pTo)) != 0)
        return nResult;
    for (x = (nBits / 28) + ((nBits % 28) == 0 ? 0 : 1); x < pTo->nCount; x++)
        pTo->pData[x] = 0;
    pTo->pData[nBits / 28] &= (int)(((unsigned int)1 << (unsigned int)(nBits % 28)) - (unsigned int)1);
    Clamp_14144DBB0(pTo);
    return 0;
}
