// Rebuilds a hash index over an array of 64-bit keys: rounds the bucket count up to a power of two, allocates the
// buckets (all empty), chains each entry into its bucket by the key's hash, then frees the old buckets.
extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)

struct Allocator_140AB4460
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};

struct Entry_140AB4460
{
    unsigned long long nKey;                // 0x00
    void* pValue;                           // 0x08
};

struct Index_140AB4460
{
    unsigned int* pBuckets;                 // 0x00
    Entry_140AB4460* pEntries;              // 0x08
    unsigned int* pNext;                    // 0x10
    Allocator_140AB4460* pAllocator;        // 0x18
    unsigned int nBuckets;                  // 0x20
    unsigned int nCount;                    // 0x24
};

static inline unsigned long long Hash_140AB4460(unsigned long long k)
{
    k ^= k >> 33;
    k *= 0xFF51AFD7ED558CCDull;
    k ^= k >> 33;
    k *= 0xC4CEB9FE1A85EC53ull;
    k ^= k >> 33;
    return k;
}

// 0x0000000140AB4460
void sub_0000000140AB4460(Index_140AB4460* pThis, unsigned int nBuckets)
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
            unsigned int nSlot = (unsigned int)Hash_140AB4460(pThis->pEntries[i].nKey) & (nBuckets - 1);
            pThis->pNext[i] = pBuckets[nSlot];
            pBuckets[nSlot] = i;
        }
    }
    pThis->pAllocator->Free(pThis->pBuckets);
    pThis->nBuckets = nBuckets;
    pThis->pBuckets = pBuckets;
}
