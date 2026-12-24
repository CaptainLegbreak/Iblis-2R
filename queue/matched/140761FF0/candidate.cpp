struct Pair_140761FF0
{
    unsigned int nKey;
    int nValue;
};

struct Table_140761FF0
{
    Pair_140761FF0* pEntries;
    unsigned long long nCount;
};

// Looks a key up in a table of {key, value} pairs sorted by key (binary search for the first key not below it) and
// returns its value, or -1 when the key is not there.
// 0x0000000140761FF0
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey)
{
    Pair_140761FF0* pFirst = pTable->pEntries;
    Pair_140761FF0* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_140761FF0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}
