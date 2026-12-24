// Binary search (lower bound) in a sorted array of 12-byte entries keyed by two ints.
struct Entry_1404C9820
{
    int nKey;
    int nSubKey;
    int nValue;
};
struct Array_1404C9820
{
    Entry_1404C9820* pData;
    unsigned long long nCount;
};

inline bool IsLess_1404C9820(const Entry_1404C9820& a, const Entry_1404C9820& b) { return a.nKey < b.nKey ? true : a.nKey > b.nKey ? false : a.nSubKey < b.nSubKey; }

// 0x00000001404C9820
Entry_1404C9820* sub_00000001404C9820(Array_1404C9820* pArray, const Entry_1404C9820* pKey)
{
    Entry_1404C9820* pFirst = pArray->pData;
    Entry_1404C9820* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1404C9820* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_1404C9820(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
