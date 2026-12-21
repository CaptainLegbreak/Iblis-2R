// Finds a (64-bit, 8-bit) key in the hash index rebuilt by 0x140B69E70 (boost-style hash_combine of the two parts):
// returns the entry's index (or 0xFFFFFFFF) and the link that holds it, for insertion or removal.
struct Allocator_140B69E70;

struct Entry_140B69E70
{
    unsigned long long nKey;                // 0x00
    unsigned char nSubKey;                  // 0x08
    void* pValue;                           // 0x10
};

struct Key_140B69D80
{
    unsigned long long nKey;                // 0x00
    unsigned char nSubKey;                  // 0x08
};

struct Found_140B69D80
{
    unsigned int nIndex;                    // 0x00
    unsigned int* pLink;                    // 0x08
};

struct Index_140B69E70
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B69E70* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B69E70* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24

    Found_140B69D80 sub_0000000140B69D80(const Key_140B69D80& tKey);
};

static inline unsigned long long Hash_140B69E70(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

// 0x0000000140B69D80
Found_140B69D80 Index_140B69E70::sub_0000000140B69D80(const Key_140B69D80& tKey)
{
    Index_140B69E70* pThis = this;
    unsigned long long nSeed = Hash_140B69E70(tKey.nKey);
    unsigned int nHash = (unsigned int)nSeed ^ (unsigned int)(Hash_140B69E70(tKey.nSubKey) + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2));
    unsigned int* pLink = &pThis->pBuckets[nHash & (pThis->nBuckets - 1)];
    unsigned int nIndex = *pLink;
    while (nIndex != 0xFFFFFFFF)
    {
        const Entry_140B69E70& tEntry = pThis->pEntries[nIndex];
        if (tEntry.nKey == tKey.nKey && tEntry.nSubKey == tKey.nSubKey)
            break;
        pLink = &pThis->pNext[nIndex];
        nIndex = *pLink;
    }
    Found_140B69D80 tFound;
    tFound.nIndex = nIndex;
    tFound.pLink = pLink;
    return tFound;
}
