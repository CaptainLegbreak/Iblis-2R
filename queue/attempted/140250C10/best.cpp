struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};

struct Table_140250C10
{
    Entry_140250C10* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

inline Entry_140250C10* LowerBound_140250C10(Entry_140250C10* pFirst, Entry_140250C10* pLast, const int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_140250C10* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// Binary search of a table sorted by key; returns the entry with nKey or null.
// 0x0000000140250C10
Entry_140250C10* sub_0000000140250C10(Table_140250C10* pTable, int nKey)
{
    Entry_140250C10* pFound = LowerBound_140250C10(pTable->pEntries, pTable->pEntries + pTable->nCount, nKey);
    if (pFound != pTable->pEntries + pTable->nCount && pFound->nKey == nKey)
    {
        int nIndex = (int)(pFound - pTable->pEntries);
        if (nIndex >= 0)
            return &pTable->pEntries[nIndex];
    }
    return nullptr;
}
