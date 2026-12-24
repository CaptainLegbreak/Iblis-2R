// 0x0000000140077F70: blz chained_hash_table::rehash for a set keyed by a string view (hash 0x14005F960): minimum bucket count from size and load factor, power of two from 8, zeroed buckets, nodes moved,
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
DamageAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the engine allocator seen through its vtable as a plain struct of function pointers

typedef unsigned long long uint64_t;
uint64_t sub_000000014005F960(const void* key, uint64_t len);   // 0x000000014005F960

struct Node_140077F70
{
    Node_140077F70* pNext;                  // 0x00
    const char* pKey;                       // 0x08  the key's text
    unsigned long long nKeyLength;          // 0x10
};

struct Set_140077F70
{
    unsigned long long nBucketCount;        // 0x00
    Node_140077F70** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

};

// 0x0000000140077F70
void sub_0000000140077F70(Set_140077F70* pMap, unsigned long long nRequested)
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
    DamageAllocator* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    Node_140077F70** ppNewBuckets = static_cast<Node_140077F70**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_140077F70*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;
    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_140077F70* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const char* pKey = pNode->pKey;
                const unsigned long long nHash = sub_000000014005F960(pKey, pNode->nKeyLength);
                Node_140077F70** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_140077F70* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }
    Node_140077F70** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = sub_0000000140B3AC60();
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
