// iblis: std:c++17
// Finds the entry with the given key in a table sorted by key (a lower bound, then an equality check); returns the
// end of the table when the key is not there.
struct Entry_140926450
{
    unsigned int nKey;                  // 0x00
    char pad0x04[0x1C];
};

struct Table_140926450
{
    Entry_140926450* pEntries;          // 0x00
    unsigned long long nEntries;        // 0x08
};

// The table's lower bound (inlined).
inline Entry_140926450* LowerBound_140926450(Entry_140926450* pFirst, Entry_140926450* pLast, const unsigned int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_140926450* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// 0x0000000140926450
Entry_140926450* sub_0000000140926450(const Table_140926450* pTable, const unsigned int* pKey)
{
    Entry_140926450* pEnd = pTable->pEntries + pTable->nEntries;
    Entry_140926450* pFound = LowerBound_140926450(pTable->pEntries, pEnd, *pKey);
    Entry_140926450* pResult = pEnd;
    if (pFound == pEnd || !(*pKey < pFound->nKey))
        pResult = pFound;
    return pResult;
}
