// blz chained_hash_table::rehash for a map with a key of three numbers. The key's hash takes them one after another, each mixed with
// the inlined murmur3 fmix64, and the table mixes the result once more.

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

struct Node_1406D5710
{
    Node_1406D5710* pNext;                          // +0x00
    unsigned int nFirst;                            // +0x08
    int nSecond;                                    // +0x0C
    unsigned int nThird;                            // +0x10
};


struct BlzIntHashTable
{
    unsigned long long nBucketCount;                   // +0x00
    Node_1406D5710** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

    static constexpr Size max_bucket_count() { return 0x8000000000000000ull; }
};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline void HashCombine(unsigned long long& nSeed, unsigned long long nValue)
{
    nSeed = HashKey(nSeed) ^ HashKey(nValue);
}
static __forceinline unsigned long long HashNode(const Node_1406D5710* pNode)
{
    unsigned long long nSeed = 0;
    HashCombine(nSeed, pNode->nFirst);
    HashCombine(nSeed, pNode->nThird);
    HashCombine(nSeed, pNode->nSecond);
    return HashKey(nSeed);
}

struct HashTable_1406D5710;
extern HashTable_1406D5710 g_0000000141A891B0;   // 0x0000000141A891B0

// Rehashes the global int map at 0x141A891B0; the map argument is unused.
// 0x00000001406D5710
void sub_00000001406D5710(BlzIntHashTable* pUnused, unsigned long long nRequested)
{
    BlzIntHashTable* pMap = reinterpret_cast<BlzIntHashTable*>(&g_0000000141A891B0);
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
    Node_1406D5710** ppNewBuckets = static_cast<Node_1406D5710**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_1406D5710*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_1406D5710* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashNode(pNode);
                Node_1406D5710** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_1406D5710* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    Node_1406D5710** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
