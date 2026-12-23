// 0x00000001406A89D0: blz chained_hash_table::rehash for a set keyed by a string view (hash 0x140064860), with its own allocator object: minimum bucket count from size and load factor, power of two from 8, zeroed buckets, nodes moved,
// old block freed (BC_ASSERT on max_bucket_count compiled out in retail).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// an allocator object whose class this unit does not know
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
static __forceinline IAllocator_415AEB00* Allocator_1406A89D0() { return reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18); }

typedef unsigned long long uint64_t;
uint64_t sub_0000000140064860(const void* key, uint64_t len);   // 0x0000000140064860

struct Node_1406A89D0
{
    Node_1406A89D0* pNext;                  // 0x00
    const char* pKey;                       // 0x08  the key's text
    unsigned long long nKeyLength;          // 0x10
};

struct Set_1406A89D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1406A89D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

};

// 0x00000001406A89D0
void sub_00000001406A89D0(Set_1406A89D0* pMap, unsigned long long nRequested)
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
    Node_1406A89D0** ppNewBuckets = static_cast<Node_1406A89D0**>(Allocator_1406A89D0()->Alloc(nBuckets * sizeof(Node_1406A89D0*), 8));
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNewBuckets[i] = nullptr;
    if (pMap->ppBuckets)
    {
        for (unsigned long long i = 0; i < pMap->nBucketCount; ++i)
        {
            Node_1406A89D0* pNode = pMap->ppBuckets[i];
            while (pNode)
            {
                const char* pKey = pNode->pKey;
                const unsigned long long nHash = sub_0000000140064860(pKey, pNode->nKeyLength);
                Node_1406A89D0** ppBucket = &ppNewBuckets[nHash & (nBuckets - 1)];
                Node_1406A89D0* pNext = pNode->pNext;
                pNode->pNext = *ppBucket;
                *ppBucket = pNode;
                pNode = pNext;
            }
        }
    }
    Node_1406A89D0** ppOldBuckets = pMap->ppBuckets;
    Allocator_1406A89D0()->Free(ppOldBuckets);
    pMap->ppBuckets = ppNewBuckets;
    pMap->nBucketCount = nBuckets;
}
