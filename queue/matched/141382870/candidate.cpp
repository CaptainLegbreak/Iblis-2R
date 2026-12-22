// 0x0000000141382870: blz chained_hash_table::rehash for a set keyed by a message (hash 0x141379330): minimum bucket count from size and load factor, power of two from 8, zeroed buckets, nodes moved,
// old block freed (BC_ASSERT on max_bucket_count compiled out in retail).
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
DamageAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

struct Key_141379330;
struct KeyHash_141379330
{
    unsigned long long operator()(const Key_141379330& tKey) const;   // 0x0000000141379330
};

struct Node_141382870
{
    Node_141382870* pNext;                  // 0x00
    char tKey[0x28];                        // 0x08  the key message
};

struct Set_141382870
{
    unsigned long long nBucketCount;        // 0x00
    Node_141382870** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

};

// 0x0000000141382870
void sub_0000000141382870(Set_141382870* pMap, unsigned long long nRequested)
{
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
    DamageAllocator* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_141382870** ppNewBuckets = static_cast<Node_141382870**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_141382870*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;
    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_141382870* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = KeyHash_141379330()(*reinterpret_cast<const Key_141379330*>(pNode->tKey));
                Node_141382870** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_141382870* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }
    Node_141382870** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = sub_0000000140BB4BD0();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
