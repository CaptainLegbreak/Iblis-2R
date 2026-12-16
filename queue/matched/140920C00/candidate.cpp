// Binary search (lower bound) in a sorted array of 24-byte entries keyed by two unsigned ints.
struct Entry_140920C00
{
    unsigned int nKey;
    unsigned int nSubKey;
    unsigned int nValue;
    unsigned int unk0x0C;
    unsigned long long unk0x10;
};
struct Array_140920C00
{
    Entry_140920C00* pData;
    unsigned long long nCount;
};

inline bool IsLess_140920C00(const Entry_140920C00& tLeft, const Entry_140920C00& tRight)
{
    return tLeft.nKey < tRight.nKey || (!(tRight.nKey < tLeft.nKey) && tLeft.nSubKey < tRight.nSubKey);
}

// 0x0000000140920C00
Entry_140920C00* sub_0000000140920C00(Array_140920C00* pArray, const Entry_140920C00* pKey)
{
    Entry_140920C00* pFirst = pArray->pData;
    Entry_140920C00* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_140920C00* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_140920C00(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
