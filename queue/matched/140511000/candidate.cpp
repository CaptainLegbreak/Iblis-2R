// blz chained_hash_table::rehash for a map keyed by an unsigned byte, hashed with the inlined murmur3 fmix64 of the key.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UIntHashNode_140511000
{
    UIntHashNode_140511000* pNext;                  // +0x00
    char aUnk08[8];                                 // +0x08
    unsigned char nKey;                             // +0x10
};

struct UIntHashTable_140511000
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_140511000** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// 0x0000000140511000
void sub_0000000140511000(UIntHashTable_140511000* pMap, unsigned long long nRequested)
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

    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    UIntHashNode_140511000** ppNewBuckets = static_cast<UIntHashNode_140511000**>(pfAlloc(pAllocator, nBuckets * sizeof(UIntHashNode_140511000*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            UIntHashNode_140511000* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                UIntHashNode_140511000** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                UIntHashNode_140511000* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    UIntHashNode_140511000** ppOldBuckets = pMap->ppBuckets;
    sub_0000000140B3AC60()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
