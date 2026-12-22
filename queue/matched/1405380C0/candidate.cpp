// Binary search (lower bound) in a sorted array of 12-byte entries keyed by two ints.
struct Entry_1405380C0
{
    int nKey;
    int nSubKey;
    int nValue;
};
struct Array_1405380C0
{
    Entry_1405380C0* pData;
    unsigned long long nCount;
};

inline bool IsLess_1405380C0(const Entry_1405380C0& a, const Entry_1405380C0& b) { return a.nKey < b.nKey ? true : a.nKey > b.nKey ? false : a.nSubKey < b.nSubKey; }

// 0x00000001405380C0
Entry_1405380C0* sub_00000001405380C0(Array_1405380C0* pArray, const Entry_1405380C0* pKey)
{
    Entry_1405380C0* pFirst = pArray->pData;
    Entry_1405380C0* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1405380C0* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_1405380C0(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
