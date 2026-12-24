// Binary search (lower bound) in a sorted array of 24-byte entries keyed by two unsigned ints.
struct Entry_1408AF610
{
    unsigned int nKey;
    unsigned int nSubKey;
    unsigned int nValue;
    unsigned int unk0x0C;
    unsigned long long unk0x10;
};
struct Array_1408AF610
{
    Entry_1408AF610* pData;
    unsigned long long nCount;
};

inline bool IsLess_1408AF610(const Entry_1408AF610& tLeft, const Entry_1408AF610& tRight)
{
    return tLeft.nKey < tRight.nKey || (!(tRight.nKey < tLeft.nKey) && tLeft.nSubKey < tRight.nSubKey);
}

// 0x00000001408AF610
Entry_1408AF610* sub_00000001408AF610(Array_1408AF610* pArray, const Entry_1408AF610* pKey)
{
    Entry_1408AF610* pFirst = pArray->pData;
    Entry_1408AF610* pLast = pArray->pData + pArray->nCount;
    while (pFirst != pLast)
    {
        Entry_1408AF610* pMid = pFirst + (pLast - pFirst) / 2;
        if (IsLess_1408AF610(*pMid, *pKey))
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
