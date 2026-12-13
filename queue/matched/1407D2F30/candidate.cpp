struct Pair_1407D2F30
{
    unsigned int nKey;
    int nValue;
};

struct Table_1407D2F30
{
    Pair_1407D2F30* pEntries;
    unsigned long long nCount;
};

// Looks a key up in a table of {key, value} pairs sorted by key (binary search for the first key not below it) and
// returns its value, or -1 when the key is not there.
// 0x00000001407D2F30
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey)
{
    Pair_1407D2F30* pFirst = pTable->pEntries;
    Pair_1407D2F30* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_1407D2F30* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}
