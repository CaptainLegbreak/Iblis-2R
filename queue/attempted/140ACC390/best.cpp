static inline unsigned long long Hash_140ACC390(unsigned int nKey)
{
    unsigned int nHash = nKey;
    nHash ^= nHash >> 16;
    nHash *= 0x85EBCA6B;
    nHash ^= nHash >> 13;
    nHash *= 0xC2B2AE35;
    return (unsigned long long)nHash ^ (nHash >> 16);
}

struct Entry_140ACC390
{
    unsigned int nKey;   // 0x00
    unsigned int nPad04;   // 0x04
    unsigned long long nValue08;   // 0x08
    unsigned long long nValue10;   // 0x10
};
struct HashMap_140ACC390
{
    unsigned int* pBuckets;   // 0x00
    Entry_140ACC390* pEntries;   // 0x08
    unsigned int* pNext;   // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;   // 0x20
    unsigned int nCount;   // 0x24

    void Remove(unsigned int* pLink, unsigned int nIndex)
    {
        *pLink = pNext[nIndex];
        unsigned int nLast = nCount - 1;
        nCount = nLast;
        Entry_140ACC390* pRemoved = &pEntries[nIndex];
        if (nIndex != nLast)
        {
            Entry_140ACC390* pLast = &pEntries[nLast];
            unsigned int nLastKey = pLast->nKey;
            unsigned int* pLastLink = &pBuckets[Hash_140ACC390(nLastKey) & (nBucketCount - 1)];
            unsigned int nCur = *pLastLink;
            while (nCur != 0xFFFFFFFF)
            {
                if (pEntries[nCur].nKey == nLastKey)
                {
                    break;
                }
                pLastLink = &pNext[nCur];
                nCur = *pLastLink;
            }
            *pRemoved = *pLast;
            *pLastLink = nIndex;
            pNext[nIndex] = pNext[nCount];
        }
    }
};


// Removes the key from the hash map, moving the last entry into the freed slot. Returns false when the key is absent.
// 0x0000000140ACC390
bool sub_0000000140ACC390(HashMap_140ACC390* pMap, const unsigned int* pKey)
{
    if (!pMap->pBuckets)
    {
        return false;
    }
    unsigned int nKey = *pKey;
    unsigned int* pLink = &pMap->pBuckets[Hash_140ACC390(nKey) & (pMap->nBucketCount - 1)];
    unsigned int nIndex = *pLink;
    while (nIndex != 0xFFFFFFFF)
    {
        if (pMap->pEntries[nIndex].nKey == nKey)
        {
            pMap->Remove(pLink, nIndex);
            return true;
        }
        pLink = &pMap->pNext[nIndex];
        nIndex = *pLink;
    }
    return false;
}
