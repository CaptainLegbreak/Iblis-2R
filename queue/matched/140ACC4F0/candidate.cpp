struct Entry_140ACC4F0
{
    unsigned int nKey;   // 0x00
    char pad04[0x18 - 0x04];
};
struct HashMap_140ACC4F0
{
    unsigned int* pBuckets;   // 0x00
    Entry_140ACC4F0* pEntries;   // 0x08
    unsigned int* pNext;   // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;   // 0x20
};

// Looks the key up in the hash map (murmur3 finalizer hash, chained through index lists) and returns its entry.
// 0x0000000140ACC4F0
Entry_140ACC4F0* sub_0000000140ACC4F0(HashMap_140ACC4F0* pMap, const unsigned int* pKey)
{
    unsigned int nKey = *pKey;
    unsigned int nHash = nKey;
    nHash ^= nHash >> 16;
    nHash *= 0x85EBCA6B;
    nHash ^= nHash >> 13;
    nHash *= 0xC2B2AE35;
    unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
    if (!pMap->pBuckets)
    {
        return 0;
    }
    unsigned int nIndex = pMap->pBuckets[nSlot & (pMap->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        Entry_140ACC4F0* pEntry = &pMap->pEntries[nIndex];
        if (pEntry->nKey == nKey)
        {
            return pEntry;
        }
        nIndex = pMap->pNext[nIndex];
    }
    return 0;
}
