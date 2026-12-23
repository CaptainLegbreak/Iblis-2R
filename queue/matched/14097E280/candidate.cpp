// Ported by tools/clone_port.py from the verified 0x0000000140843860 (sub_140843860): the same code once relocations are masked.
// Chained hash table rehash for a map keyed by 16-bit signed; copied from verified rehash 0x140D647B0.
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

struct BlzHashNode
{
    BlzHashNode* pNext;                              // +0x00
    unsigned int nKey;                                  // +0x08
};

struct BlzHashTable
{
    unsigned long long nBucketCount;                 // +0x00
    BlzHashNode** ppBuckets;                         // +0x08
    unsigned long long nSize;                        // +0x10
    float fMaxLoadFactor;                            // +0x18
};

static __forceinline unsigned long long HashKey(long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct Map_14097CA70;
extern Map_14097CA70 g_0000000141D0D258;   // 0x0000000141D0D258

// Rehashes the global map at 0x141D0D258.
// 0x000000014097E280
void sub_000000014097E280(BlzHashTable* pUnused, unsigned long long nRequested)
{
    BlzHashTable* pMap = reinterpret_cast<BlzHashTable*>((char*)&g_0000000141D0D258);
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
    BlzHashNode** ppNewBuckets = static_cast<BlzHashNode**>(pfAlloc(pAllocator, nBuckets * sizeof(BlzHashNode*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            BlzHashNode* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                BlzHashNode** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                BlzHashNode* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    BlzHashNode** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
