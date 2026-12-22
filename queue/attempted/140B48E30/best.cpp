// 0x0000000140B48E30  removes the entry with the given key from a hash map chained through index lists (the same
// map as the verified 0x140B493E0): unlinks it, then moves the last entry into its slot and relinks that one.

struct IAllocator_140B493E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B493E0
{
    unsigned int nKey;                      // 0x00
    char pad04[0xC];
};

// A hash map chained through index lists, buckets sized to a power of two.
struct HashMap_140B493E0
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B493E0* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    IAllocator_140B493E0* pAllocator;       // 0x18
    unsigned int nBucketCount;              // 0x20
    unsigned int nCount;                    // 0x24

    __forceinline unsigned long long Slot(unsigned int nKey) const
    {
        unsigned int nHash = nKey;
        nHash ^= nHash >> 16;
        nHash *= 0x85EBCA6B;
        nHash ^= nHash >> 13;
        nHash *= 0xC2B2AE35;
        return ((unsigned long long)nHash ^ (nHash >> 16)) & (nBucketCount - 1);
    }
    __forceinline unsigned int* FindLink(unsigned int nKey)
    {
        unsigned int* pLink = &pBuckets[Slot(nKey)];
        for (unsigned int nIndex = *pLink; nIndex != 0xFFFFFFFF; nIndex = *pLink)
        {
            if (pEntries[nIndex].nKey == nKey)
                break;
            pLink = &pNext[nIndex];
        }
        return pLink;
    }
    bool Erase(const unsigned int* pKey);
};

// 0x0000000140B48E30
bool HashMap_140B493E0::Erase(const unsigned int* pKey)
{
    if (!pBuckets)
        return false;
    unsigned int nKey = *pKey;
    unsigned int* pLink = &pBuckets[Slot(nKey)];
    for (unsigned int nIndex = *pLink; nIndex != 0xFFFFFFFF; nIndex = *pLink)
    {
        if (pEntries[nIndex].nKey == nKey)
        {
            *pLink = pNext[nIndex];
            unsigned int nLast = --nCount;
            if (nIndex != nLast)
            {
                unsigned int* pLastLink = FindLink(pEntries[nLast].nKey);
                pEntries[nIndex] = pEntries[nLast];
                *pLastLink = nIndex;
                pNext[nIndex] = pNext[nCount];
            }
            return true;
        }
        pLink = &pNext[nIndex];
    }
    return false;
}
