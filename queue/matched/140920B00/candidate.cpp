// Binary search (lower bound) in a sorted array of 12-byte entries keyed by two ints.
struct Entry_140920B00
{
    int nKey;
    int nSubKey;
    int nValue;
};
struct Array_140920B00
{
    Entry_140920B00* pData;
    unsigned long long nCount;
};

inline bool IsLess_140920B00(const Entry_140920B00& tLeft, const Entry_140920B00& tRight)
{
    return tLeft.nKey < tRight.nKey || (!(tRight.nKey < tLeft.nKey) && tLeft.nSubKey < tRight.nSubKey);
}

// 0x0000000140920B00
Entry_140920B00* sub_0000000140920B00(Array_140920B00* pArray, const Entry_140920B00* pKey)
{
    Entry_140920B00* pFirst = pArray->pData;
    Entry_140920B00* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140920B00* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_140920B00(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
