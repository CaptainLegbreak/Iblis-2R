// Binary search (lower bound) in a sorted array of 12-byte entries keyed by two ints.
struct Entry_1408AF510
{
    int nKey;
    int nSubKey;
    int nValue;
};
struct Array_1408AF510
{
    Entry_1408AF510* pData;
    unsigned long long nCount;
};

inline bool IsLess_1408AF510(const Entry_1408AF510& tLeft, const Entry_1408AF510& tRight)
{
    return tLeft.nKey < tRight.nKey || (!(tRight.nKey < tLeft.nKey) && tLeft.nSubKey < tRight.nSubKey);
}

// 0x00000001408AF510
Entry_1408AF510* sub_00000001408AF510(Array_1408AF510* pArray, const Entry_1408AF510* pKey)
{
    Entry_1408AF510* pFirst = pArray->pData;
    Entry_1408AF510* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408AF510* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_1408AF510(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
