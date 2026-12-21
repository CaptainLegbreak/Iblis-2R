// blz chained_hash_table::emplace for a set keyed by a 64-bit value (node: next, 64-bit key), hashed with
// the inlined murmur3 fmix64 of the key, like the rehash at 0x140A1E3E0.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    unsigned long long nKey;                        // +0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;                // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Hash_1405BBDA0;
void sub_0000000140A1E3E0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0
bool sub_0000000140A1E360(Hash_1405BBDA0* pHash);   // 0x0000000140A1E360

struct InsertResult_140B1B630
{
    BlzIntHashNode* pNode;                          // +0x00
    BlzIntHashNode** ppBucket;                      // +0x08
    BlzIntHashNode** ppEnd;                         // +0x10
    bool bInserted;                                 // +0x18
    void Set(BlzIntHashNode* pFound, BlzIntHashNode** ppAt, BlzIntHashTable* pMap, bool bNew)
    {
        pNode = pFound;
        ppBucket = ppAt;
        ppEnd = pMap->ppBuckets + pMap->nBucketCount;
        bInserted = bNew;
    }
};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

// Finds the key, or adds a node for it (rehashing when the table gets too full); returns where it is.
// 0x0000000140B1B630
InsertResult_140B1B630* sub_0000000140B1B630(BlzIntHashTable* pMap, InsertResult_140B1B630* pResult, const unsigned long long* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140A1E3E0_Rehash(pMap, pMap->nBucketCount);
    unsigned long long nKey = *pKey;
    BlzIntHashNode** ppBucket = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBucketCount - 1)];
    BlzIntHashNode** ppLink = ppBucket;
    for (BlzIntHashNode* pNode = *ppBucket; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppLink = &pNode->pNext;
    if (*ppLink)
    {
        pResult->Set(*ppLink, ppBucket, pMap, false);
        return pResult;
    }
    BlzIntHashNode* pNew = (BlzIntHashNode*)sub_0000000140BB4BD0()->Allocate(0x10, 0x10);
    pNew->pNext = nullptr;
    pNew->nKey = *pKey;
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_0000000140A1E360((Hash_1405BBDA0*)pMap))
        ppBucket = &pMap->ppBuckets[HashKey(*pKey) & (pMap->nBucketCount - 1)];
    pResult->Set(pNew, ppBucket, pMap, true);
    return pResult;
}
