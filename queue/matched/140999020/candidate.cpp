// iblis: std:c++17
// Finds the entry with the given key in a table sorted by key (a lower bound, then an equality check); returns the
// end of the table when the key is not there.
struct Entry_140999020
{
    unsigned int nKey;                  // 0x00
    char pad0x04[0x1C];
};

struct Table_140999020
{
    Entry_140999020* pEntries;          // 0x00
    unsigned long long nEntries;        // 0x08
};

// The table's lower bound (inlined).
inline Entry_140999020* LowerBound_140999020(Entry_140999020* pFirst, Entry_140999020* pLast, const unsigned int& nKey)
{
    while (pFirst != pLast)
    {
        Entry_140999020* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}

// 0x0000000140999020
Entry_140999020* sub_0000000140999020(const Table_140999020* pTable, const unsigned int* pKey)
{
    Entry_140999020* pEnd = pTable->pEntries + pTable->nEntries;
    Entry_140999020* pFound = LowerBound_140999020(pTable->pEntries, pEnd, *pKey);
    Entry_140999020* pResult = pEnd;
    if (pFound == pEnd || !(*pKey < pFound->nKey))
        pResult = pFound;
    return pResult;
}
