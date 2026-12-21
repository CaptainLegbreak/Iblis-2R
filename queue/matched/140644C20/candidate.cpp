// iblis: std:c++17
// Finds the entry with the given key in a table sorted by key (a lower bound, then an equality check); returns the
// end of the table when the key is not there.
struct Entry_140644C20
{
    int nKey;                  // 0x00
    char pad0x04[0x3C];
};

struct Table_140644C20
{
    Entry_140644C20* pEntries;          // 0x00
    unsigned long long nEntries;        // 0x08
};

// The table's lower bound (inlined).
inline Entry_140644C20* LowerBound_140644C20(Entry_140644C20* pFirst, Entry_140644C20* pLast, const int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_140644C20* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// 0x0000000140644C20
Entry_140644C20* sub_0000000140644C20(const Table_140644C20* pTable, const int* pKey)
{
    Entry_140644C20* pEnd = pTable->pEntries + pTable->nEntries;
    Entry_140644C20* pFound = LowerBound_140644C20(pTable->pEntries, pEnd, *pKey);
    Entry_140644C20* pResult = pEnd;
    if (pFound == pEnd || !(*pKey < pFound->nKey))
        pResult = pFound;
    return pResult;
}
