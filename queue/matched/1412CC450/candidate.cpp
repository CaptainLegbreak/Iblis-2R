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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
struct Hash_14054D2D0;

void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0
bool sub_00000001409AB750(Hash_14054D2D0* pHash);   // 0x00000001409AB750

struct Iterator_1412CC450
{
    Iterator_1412CC450(BlzIntHashNode* pN, BlzIntHashNode** ppB, BlzIntHashNode** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    BlzIntHashNode* pNode;                  // 0x00
    BlzIntHashNode** ppBucket;              // 0x08
    BlzIntHashNode** ppEnd;                 // 0x10
};
struct InsertResult_1412CC450
{
    InsertResult_1412CC450(const Iterator_1412CC450& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1412CC450 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static __forceinline unsigned long long HashKey_1412CC450(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

struct HashSet_1412CC450 : BlzIntHashTable
{
    InsertResult_1412CC450 sub_00000001412CC450(const unsigned long long& nKey);
};

// 0x00000001412CC450
InsertResult_1412CC450 HashSet_1412CC450::sub_00000001412CC450(const unsigned long long& nKey)
{
    unsigned long long nHash = HashKey_1412CC450(nKey);
    if (!ppBuckets)
        sub_00000001409AB7D0_Rehash(this, nBucketCount);
    BlzIntHashNode** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    BlzIntHashNode** ppSlot = ppBucket;
    for (BlzIntHashNode* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_1412CC450(Iterator_1412CC450(*ppSlot, ppBucket, ppBuckets + nBucketCount), false);

    BlzIntHashNode* pNode = (BlzIntHashNode*)sub_0000000140B3AC60()->Allocate(0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    *ppSlot = pNode;
    ++nSize;
    if (sub_00000001409AB750((Hash_14054D2D0*)this))
        ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    return InsertResult_1412CC450(Iterator_1412CC450(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
