// blz chained_hash_table::rehash for a map keyed by an unsigned int, hashed with the inlined murmur3 fmix64 of the key.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct UIntHashNode_1409E9040
{
    UIntHashNode_1409E9040* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};

struct UIntHashTable_1409E9040
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_1409E9040** ppBuckets;             // +0x08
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

// 0x00000001409E9040
void sub_00000001409E9040(UIntHashTable_1409E9040* pMap, unsigned long long nRequested)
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
    UIntHashNode_1409E9040** ppNewBuckets = static_cast<UIntHashNode_1409E9040**>(pAllocator->Allocate(nBuckets * sizeof(UIntHashNode_1409E9040*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            UIntHashNode_1409E9040* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const unsigned long long nHash = HashKey(pNode->nKey);
                UIntHashNode_1409E9040** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                UIntHashNode_1409E9040* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    UIntHashNode_1409E9040** ppOldBuckets = pMap->ppBuckets;
    sub_0000000140B3AC60()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
