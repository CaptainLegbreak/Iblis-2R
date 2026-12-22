// blz chained_hash_table::rehash for a map keyed by (id, kind, flag, optional value), hashed by packing the murmur3
// fmix64 of the id with the other parts.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140C206F0
{
    Node_140C206F0* pNext;                  // +0x00
    unsigned long long nKey;                        // +0x08
    unsigned char nKind;                            // +0x10
    bool bFlag;                                     // +0x11
    int nValue;                                     // +0x14
    bool bHasValue;                                 // +0x18
};

struct Table_140C206F0
{
    unsigned long long nBucketCount;                // +0x00
    Node_140C206F0** ppBuckets;             // +0x08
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

// 0x0000000140C206F0
void sub_0000000140C206F0(Table_140C206F0* pMap, unsigned long long nRequested)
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

    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    Node_140C206F0** ppNewBuckets = static_cast<Node_140C206F0**>(pfAlloc(pAllocator, nBuckets * sizeof(Node_140C206F0*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;

    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_140C206F0* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                unsigned long long nHash = HashKey(pNode->nKey);
                nHash = (nHash << 5) | ((unsigned long long)(unsigned char)(pNode->nKind > 3 ? 0 : pNode->nKind) << 1) | pNode->bFlag;
                nHash = (nHash << 4) | (long long)(pNode->bHasValue ? pNode->nValue : 8);
                Node_140C206F0** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_140C206F0* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }

    Node_140C206F0** ppOldBuckets = pMap->ppBuckets;
    sub_0000000140BB4BD0()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
