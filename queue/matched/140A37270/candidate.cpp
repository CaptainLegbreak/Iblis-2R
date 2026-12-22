// 0x0000000140A37270: blz chained_hash_table::rehash for a set keyed by a wide string view (hash 0x140064860 over its bytes): minimum bucket count from size and load factor, power of two from 8, zeroed buckets, nodes moved,
// old block freed (BC_ASSERT on max_bucket_count compiled out in retail).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Node_140A37270
{
    Node_140A37270* pNext;                  // 0x00
    const wchar_t* pKey;                    // 0x08  the key's text
    unsigned long long nKeyLength;          // 0x10
};

struct Set_140A37270
{
    unsigned long long nBucketCount;        // 0x00
    Node_140A37270** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

};

// 0x0000000140A37270
void sub_0000000140A37270(Set_140A37270* pMap, unsigned long long nRequested)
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
    Node_140A37270** ppNewBuckets = static_cast<Node_140A37270**>(sub_0000000140BB4BD0()->Alloc(nBuckets * sizeof(Node_140A37270*), 16));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;
    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_140A37270* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const wchar_t* pKey = pNode->pKey;
                const unsigned long long nHash = sub_0000000140064860(pKey, pNode->nKeyLength * sizeof(wchar_t));
                Node_140A37270** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_140A37270* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }
    Node_140A37270** ppOldBuckets = pMap->ppBuckets;
    sub_0000000140BB4BD0()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
