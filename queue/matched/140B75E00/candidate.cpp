struct Entry_140B75E00
{
    unsigned long long nKey;                // 0x00
    unsigned long long nValue;              // 0x08
};

struct Link_140B75E00
{
    unsigned int nIndex;                    // 0x00
    unsigned int* pLink;                    // 0x08
};

// A hash index over a dense array of entries: chains of 32-bit indices, 0xFFFFFFFF ending each.
struct Index_140B75E00
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B75E00* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    void* pAllocator;                       // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    static unsigned int Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return (unsigned int)k;
    }

    __forceinline unsigned int Find(const unsigned long long& nKey, unsigned int*& pLink) const
    {
        pLink = &pBuckets[Hash(nKey) & (nBuckets - 1)];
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

    bool sub_0000000140B75E00(const unsigned long long& nKey);
};

// Removes a key: unlinks its entry and moves the last entry into its place.
// 0x0000000140B75E00
bool Index_140B75E00::sub_0000000140B75E00(const unsigned long long& nKey)
{
    if (!pBuckets)
        return false;
    unsigned int* pLink;
    const unsigned int nIndex = Find(nKey, pLink);
    if (nIndex == 0xFFFFFFFF)
        return false;
    *pLink = pNext[nIndex];
    Entry_140B75E00& tHole = pEntries[nIndex];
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
