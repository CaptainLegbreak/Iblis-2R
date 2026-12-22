// Inserts a 64-bit key into a chained hash set if it isn't there, allocating the buckets on first use and growing
// the table when it gets too full; returns where the key is and whether it was inserted.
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

struct Iterator_141357A80
{
    Iterator_141357A80(BlzIntHashNode* pN, BlzIntHashNode** ppB, BlzIntHashNode** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    BlzIntHashNode* pNode;                  // 0x00
    BlzIntHashNode** ppBucket;              // 0x08
    BlzIntHashNode** ppEnd;                 // 0x10
};
struct InsertResult_141357A80
{
    InsertResult_141357A80(const Iterator_141357A80& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_141357A80 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static __forceinline unsigned long long HashKey_141357A80(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashSet_141357A80 : BlzIntHashTable
{
    InsertResult_141357A80 sub_0000000141357A80(const unsigned long long& nKey);
};

// 0x0000000141357A80
InsertResult_141357A80 HashSet_141357A80::sub_0000000141357A80(const unsigned long long& nKey)
{
    unsigned long long nHash = HashKey_141357A80(nKey);
    if (!ppBuckets)
        sub_0000000140A1E3E0_Rehash(this, nBucketCount);
    BlzIntHashNode** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    BlzIntHashNode** ppSlot = ppBucket;
    for (BlzIntHashNode* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_141357A80(Iterator_141357A80(*ppSlot, ppBucket, ppBuckets + nBucketCount), false);

    BlzIntHashNode* pNode = (BlzIntHashNode*)sub_0000000140BB4BD0()->Allocate(0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    *ppSlot = pNode;
    ++nSize;
    if (sub_0000000140A1E360((Hash_1405BBDA0*)this))
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    return InsertResult_141357A80(Iterator_141357A80(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
