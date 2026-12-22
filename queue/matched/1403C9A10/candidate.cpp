// Blizzard chained hash rehash for DWORD identity-hashed keys; manually adapted from verified2R097460 byte-key template to this native no-mixing specialization.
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

struct IdentityHashNode_C9A10
{
    IdentityHashNode_C9A10* pNext;                          // +0x00
    unsigned nKey;                                        // +0x08
};

struct IdentityHashTable_C9A10
{
    unsigned long long nBucketCount;                   // +0x00
    IdentityHashNode_C9A10** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

};

inline unsigned long long HashKey(const unsigned&key){return key;}
// 0x00000001403C9A10
void sub_00000001403C9A10(IdentityHashTable_C9A10* pMap, unsigned long long nRequested)
{
    // Retail omits this template assertion.

    const float fSize = (float)pMap->nSize;
    unsigned long long nMinimum = (unsigned long long)(fSize / pMap->fMaxLoadFactor);
    if (fSize > (float)nMinimum * pMap->fMaxLoadFactor)
        ++nMinimum;
    [&]() { if (nMinimum < nRequested)
        nMinimum = nRequested; }();

    unsigned long long nBuckets = 8;
    while (nBuckets < nMinimum)
        nBuckets += nBuckets;

    if (nBuckets == pMap->nBucketCount && pMap->ppBuckets)
        return;

    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    IdentityHashNode_C9A10** ppNewBuckets = static_cast<IdentityHashNode_C9A10**>(pfAlloc(pAllocator, nBuckets * sizeof(IdentityHashNode_C9A10*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            IdentityHashNode_C9A10* o_pNode = pMap->ppBuckets[i];
            IdentityHashNode_C9A10*& pNode = o_pNode;
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                IdentityHashNode_C9A10** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                IdentityHashNode_C9A10* pNext=pNode->pNext;pNode->pNext=*ppBucket;*ppBucket=pNode;pNode=pNext;
            }
        }
    }

    IdentityHashNode_C9A10** ppOldBuckets = pMap->ppBuckets;
    DamageAllocator* pFreeAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    pFreeAllocator->pVTable->pfFree(pFreeAllocator, ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
