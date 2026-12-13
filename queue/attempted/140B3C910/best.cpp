struct Key_0000000140B3C910
{
    unsigned long long nLow;                // 0x00
    unsigned long long nHigh;               // 0x08

    bool operator==(const Key_0000000140B3C910& tOther) const
    {
        return nLow == tOther.nLow && nHigh == tOther.nHigh;
    }
};

struct Entry_0000000140B3C910
{
    Key_0000000140B3C910 tKey;              // 0x00
    int nSize;                              // 0x10
    char unk0x14[0x20 - 0x14];
    void* pData;                            // 0x20
};

struct Map_0000000140B3C910
{
    void* unk0x00;
    unsigned int* pBuckets;                 // 0x08
    Entry_0000000140B3C910* pEntries;       // 0x10
    unsigned int* pNext;                    // 0x18
    void* unk0x20;
    int nBuckets;                           // 0x28
};

bool sub_0000000140B3C760(void* pData, int nOffset, int nSize);   // 0x0000000140B3C760

inline Entry_0000000140B3C910* Find_0000000140B3C910(Map_0000000140B3C910* pMap, const Key_0000000140B3C910& tKey)
{
    if (!pMap->pBuckets)
        return nullptr;
    unsigned int nIndex = pMap->pBuckets[(unsigned int)tKey.nLow & (pMap->nBuckets - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        if (pMap->pEntries[nIndex].tKey == tKey)
            break;
        nIndex = pMap->pNext[nIndex];
    }
    return nIndex != 0xFFFFFFFF ? &pMap->pEntries[nIndex] : nullptr;
}

// Looks the key up in the hash map and hands the matching entry's buffer to the checker.
// 0x0000000140B3C910
bool sub_0000000140B3C910(Map_0000000140B3C910* pMap, const Key_0000000140B3C910* pKey)
{
    Entry_0000000140B3C910* pEntry = Find_0000000140B3C910(pMap, *pKey);
    if (!pEntry)
        return false;
    return sub_0000000140B3C760(pEntry->pData, 0, pEntry->nSize);
}
