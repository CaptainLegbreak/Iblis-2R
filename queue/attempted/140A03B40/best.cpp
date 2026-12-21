// A sorted table of {key, value} pairs; a set top bit on a key marks the entry, the low 31 bits are the key.
struct Entry_140A03B40
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};

struct Table_140A03B40
{
    char unk0x00[0x18];
    unsigned int nCount;                    // 0x18
    char unk0x1C[4];
    Entry_140A03B40* pEntries;              // 0x20

    unsigned int Next(unsigned int* pKey);
};

// Steps *pKey to the next key in the table and returns its value: the key one past it when present (an exact,
// unmarked match wins), else the first key above it; 0 and a zero key past the end.
// 0x0000000140A03B40
unsigned int Table_140A03B40::Next(unsigned int* pKey)
{
    const unsigned int nWanted = *pKey + 1;
    unsigned int nFound = 0;
    unsigned int nLow = 0;
    unsigned int nHigh = nCount;
    while (nLow < nHigh)
    {
        unsigned int nMid = nLow + (nHigh - nLow) / 2;
        Entry_140A03B40* pEntry = &pEntries[nMid];
        if (pEntry->nKey == nWanted)
        {
            *pKey = nWanted;
            return pEntry->nValue;
        }
        unsigned int nEntryKey = pEntry->nKey & 0x7FFFFFFF;
        if (nEntryKey == nWanted)
            nFound = pEntry->nValue;
        if (nEntryKey < nWanted)
            nLow = nMid + 1;
        else
            nHigh = nMid;
    }
    if (nFound)
        *pKey = nWanted;
    else if (nLow < nCount)
    {
        const unsigned int nNextKey = pEntries[nLow].nKey;
        const unsigned int nValue = pEntries[nLow].nValue;
        *pKey = nNextKey & 0x7FFFFFFF;
        return nValue;
    }
    else
        *pKey = 0;
    return nFound;
}
