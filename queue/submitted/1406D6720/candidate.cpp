// Ported by tools/clone_port.py from the verified 0x0000000140661C50 (sub_0000000140661C50): the same code once relocations are masked.
// blz chained_hash_table::rehash for a map keyed by a signed int (node: next, int key, int value), hashed with
// the inlined murmur3 fmix64 of the sign-extended key. Same template instance as the verified 0x14049B8A0.

using Size = unsigned long long;

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pfUnk00)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlignment);
    void (*pfUnk10)();
    void (*pfUnk18)();
    void (*pfFree)(DamageAllocator* pAllocator, void* pMemory);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    int nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

extern char g_0000000141A89278[];   // 0x0000000141A89278

// Rehashes the global int map at 0x141A89278; the map argument is unused.
// 0x00000001406D6720
void sub_00000001406D6720(BlzIntHashTable* pUnused, unsigned long long nRequested)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>(g_0000000141A89278);
    // BC_ASSERT(requested <= max_bucket_count()): compiled out of the retail build

    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    if (nMinimum < nRequested)
        nMinimum = nRequested;

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    BlzIntHashNode** ppNewBuckets = static_cast<BlzIntHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzIntHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzIntHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                BlzIntHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                BlzIntHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    BlzIntHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
