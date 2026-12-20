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

struct ByteHashNode_97460
{
    ByteHashNode_97460* pNext;                          // +0x00
    unsigned char nKey;                                        // +0x08
    int nValue;                                        // +0x0C
};


struct ByteHashTable_97460
{
    unsigned long long nBucketCount;                   // +0x00
    ByteHashNode_97460** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18

};

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

void sub_0000000140097460_Rehash(ByteHashTable_97460* pMap, unsigned long long nRequested);   // 0x0000000140097460
struct Hash_1405BBDA0;
bool sub_0000000140097DE0(Hash_1405BBDA0* pHash);   // 0x0000000140097DE0

struct Iterator_1401405B0
{
    ByteHashNode_97460* pNode;              // 0x00
    ByteHashNode_97460** ppBucket;          // 0x08
    ByteHashNode_97460** ppEnd;             // 0x10
};

struct InsertResult_1401405B0
{
    Iterator_1401405B0 tWhere;              // 0x00
    bool bInserted;                         // 0x18
};

// Inserts a byte key into a blz chained hash set unless it is there; returns the node's iterator and whether it was
// inserted (rehashing when the load factor is exceeded).
// 0x00000001401405B0
InsertResult_1401405B0* sub_00000001401405B0(ByteHashTable_97460* pMap, InsertResult_1401405B0* pResult, const unsigned char* pKey)
{
    ByteHashNode_97460** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
    {
        sub_0000000140097460_Rehash(pMap, pMap->nBucketCount);
        ppBuckets = pMap->ppBuckets;
    }
    const unsigned long long nBuckets = pMap->nBucketCount;
    ByteHashNode_97460** ppEnd = ppBuckets + nBuckets;
    ByteHashNode_97460** ppBucket = &ppBuckets[HashKey(*pKey) & (nBuckets - 1)];
    ByteHashNode_97460** ppLink = ppBucket;
    for (ByteHashNode_97460* pNode = *ppLink; pNode && *pKey != pNode->nKey; pNode = *ppLink)
        ppLink = &pNode->pNext;
    if (*ppLink)
    {
        pResult->tWhere.pNode = *ppLink;
        pResult->tWhere.ppBucket = ppBucket;
        pResult->tWhere.ppEnd = ppEnd;
        pResult->bInserted = false;
        return pResult;
    }
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
    void* (*pfAlloc)(DamageAllocator*, unsigned long long, unsigned long long) = pAllocator->pVTable->pfAlloc;
    ByteHashNode_97460* pNew = static_cast<ByteHashNode_97460*>(pfAlloc(pAllocator, 0x10, 0x10));
    pNew->pNext = nullptr;
    pNew->nKey = *pKey;
    *ppLink = pNew;
    ++pMap->nSize;
    if (sub_0000000140097DE0(reinterpret_cast<Hash_1405BBDA0*>(pMap)))
        ppBucket = &pMap->ppBuckets[HashKey(*pKey) & (pMap->nBucketCount - 1)];
    pResult->tWhere.pNode = pNew;
    pResult->tWhere.ppBucket = ppBucket;
    pResult->tWhere.ppEnd = pMap->ppBuckets + pMap->nBucketCount;
    pResult->bInserted = true;
    return pResult;
}
