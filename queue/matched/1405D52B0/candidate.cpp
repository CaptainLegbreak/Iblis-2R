// iblis: std:c++17
// Finds the entry with the given key in a table sorted by key (a lower bound, then an equality check); returns the
// end of the table when the key is not there.
struct Entry_1405D52B0
{
    int nKey;                  // 0x00
    char pad0x04[0x3C];
};

struct Table_1405D52B0
{
    Entry_1405D52B0* pEntries;          // 0x00
    unsigned long long nEntries;        // 0x08
};

// The table's lower bound (inlined).
inline Entry_1405D52B0* LowerBound_1405D52B0(Entry_1405D52B0* pFirst, Entry_1405D52B0* pLast, const int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_1405D52B0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// 0x00000001405D52B0
Entry_1405D52B0* sub_00000001405D52B0(const Table_1405D52B0* pTable, const int* pKey)
{
    Entry_1405D52B0* pEnd = pTable->pEntries + pTable->nEntries;
    Entry_1405D52B0* pFound = LowerBound_1405D52B0(pTable->pEntries, pEnd, *pKey);
    Entry_1405D52B0* pResult = pEnd;
    if (pFound == pEnd || !(*pKey < pFound->nKey))
        pResult = pFound;
    return pResult;
}
