// Rebuilds a hash index over an array of (64-bit, 8-bit) keys hashed with a boost-style hash_combine: rounds the bucket count up to a power of two, allocates the
// buckets (all empty), chains each entry into its bucket by the key's hash, then frees the old buckets.
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)

struct Allocator_140B69E70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Entry_140B69E70
{
    unsigned long long nKey;                // 0x00
    unsigned char nSubKey;                  // 0x08
    void* pValue;                           // 0x10
};

struct Index_140B69E70
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140B69E70* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140B69E70* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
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

// 0x0000000140B69E70
void sub_0000000140B69E70(Index_140B69E70* pThis, unsigned int nBuckets)
{
    if (nBuckets & (nBuckets - 1))
    {
        unsigned long nBit;
        _BitScanReverse(&nBit, nBuckets | 1);
        nBuckets = 1u << (nBit + 1);
    }
    unsigned int* pBuckets = static_cast<unsigned int*>(pThis->pAllocator->Alloc((unsigned long long)nBuckets * sizeof(unsigned int), 16));
    for (unsigned int i = 0; i < nBuckets; ++i)
        pBuckets[i] = 0xFFFFFFFF;
    if (pThis->pEntries)
    {
        for (unsigned int i = 0; i < pThis->nCount; ++i)
        {
            const Entry_140B69E70& tEntry = pThis->pEntries[i];
            unsigned long long nSeed = Hash_140B69E70(tEntry.nKey);
            unsigned int nHash = (unsigned int)nSeed ^ (unsigned int)(Hash_140B69E70(tEntry.nSubKey) + 0x9E3779B9 + (nSeed << 6) + (nSeed >> 2));
            unsigned int nSlot = nHash & (nBuckets - 1);
            pThis->pNext[i] = pBuckets[nSlot];
            pBuckets[nSlot] = i;
        }
    }
    pThis->pAllocator->Free(pThis->pBuckets);
    pThis->nBuckets = nBuckets;
    pThis->pBuckets = pBuckets;
}
