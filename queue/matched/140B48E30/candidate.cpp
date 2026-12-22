struct Entry_140B48E30
{
    unsigned int nKey;                      // 0x00
    unsigned long long nValue;              // 0x08
};

struct Link_140B48E30
{
    unsigned int nIndex;                    // 0x00
    unsigned int* pLink;                    // 0x08
};

// A hash index over a dense array of entries: chains of 32-bit indices, 0xFFFFFFFF ending each.
struct HashMap_140B493E0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B48E30* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBucketCount;                  // 0x20
    unsigned int nCount;                    // 0x24

    static unsigned long long Hash(unsigned int k)
    {
        k ^= k >> 16;
        k *= 0x85EBCA6B;
        k ^= k >> 13;
        k *= 0xC2B2AE35;
        return (unsigned long long)k ^ (k >> 16);
    }

    __forceinline unsigned int Find(const unsigned int& nKey, unsigned int*& pLink) const
    {
        pLink = &pBuckets[Hash(nKey) & (nBucketCount - 1)];
        unsigned int nIndex = *pLink;
        while (nIndex != 0xFFFFFFFF)
        {
            if (pEntries[nIndex].nKey == nKey)
                break;
            pLink = &pNext[nIndex];
            nIndex = *pLink;
        }
        return nIndex;
    }

    bool Erase(const unsigned int& nKey);
};

// Removes a key: unlinks its entry and moves the last entry into its place.
// 0x0000000140B48E30
bool HashMap_140B493E0::Erase(const unsigned int& nKey)
{
    if (!pBuckets)
        return false;
    unsigned int* pLink;
    const unsigned int nIndex = Find(nKey, pLink);
    if (nIndex == 0xFFFFFFFF)
        return false;
    *pLink = pNext[nIndex];
    Entry_140B48E30& tHole = pEntries[nIndex];
    --nCount;
    if (nIndex != nCount)
    {
        unsigned int* pLastLink;
        Find(pEntries[nCount].nKey, pLastLink);
        tHole = pEntries[nCount];
        *pLastLink = nIndex;
        pNext[nIndex] = pNext[nCount];
    }
    return true;
}
