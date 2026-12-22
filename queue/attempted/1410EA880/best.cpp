struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410EA880;
typedef void* (*AllocFn_1410EA880)(Allocator_1410EA880* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410EA880
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410EA880 pfnAlloc;             // 0x08
};
struct Allocator_1410EA880
{
    AllocatorVtbl_1410EA880* pVtbl;         // 0x00
};

struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Value_1410EA7D0;
void sub_00000001410EA5B0(Value_1410EA7D0* pThis);   // 0x00000001410EA5B0
// an owning pointer: moving it clears the source; 0x1410EA5B0 destroys it
struct Value_1410EA880
{
    void* pObject;                          // 0x00
};
struct Node_1410EA880 : UIntHashNode_14008B260
{
    Value_1410EA880 tValue;                 // 0x10
};
struct HashSet_1410EA880 : UIntHashTable_14008B260
{
    struct InsertResult_1410EA880 sub_00000001410EA880(const unsigned int& nKey, Value_1410EA880& tValue);
};
struct Iterator_1410EA880
{
    Iterator_1410EA880(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410EA880
{
    InsertResult_1410EA880(const Iterator_1410EA880& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1410EA880 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

static inline unsigned long long Hash_1410EA880(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Copies the entry (a key and a type-erased callback) into the hash map if its key isn't there, allocating the buckets on first use and doubling them
// when the map gets too full; returns where the key is and whether it was inserted.
// Builds a node from the key and the moved value, then links it in if the key isn't there yet, allocating the
// buckets on first use and doubling them when the map gets too full; when the key is there, the new node is
// destroyed again. Returns where the key is and whether it was inserted.
// 0x00000001410EA880
InsertResult_1410EA880 HashSet_1410EA880::sub_00000001410EA880(const unsigned int& nKey, Value_1410EA880& tValue)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    Allocator_1410EA880* pAllocator = (Allocator_1410EA880*)sub_0000000140BB4BD0();
    AllocFn_1410EA880 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1410EA880* pNode = (Node_1410EA880*)pfnAlloc(pAllocator, sizeof(Node_1410EA880), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKey;
    pNode->tValue.pObject = tValue.pObject;
    tValue.pObject = nullptr;
    unsigned int nNodeKey = pNode->nKey;
    UIntHashNode_14008B260** ppBucket = &ppBuckets[Hash_1410EA880(nNodeKey) & (nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pFound = *ppSlot; pFound; pFound = *ppSlot)
    {
        if (nNodeKey == pFound->nKey)
            break;
        ppSlot = &pFound->pNext;
    }
    if (UIntHashNode_14008B260* pFound = *ppSlot)
    {
        sub_00000001410EA5B0((Value_1410EA7D0*)&pNode->tValue);
        sub_0000000140BB4BD0()->Free(pNode);
        return InsertResult_1410EA880(Iterator_1410EA880(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = *ppSlot;
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140097280(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1410EA880(pNode->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410EA880(Iterator_1410EA880(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
