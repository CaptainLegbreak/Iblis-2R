struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_14029DB30;
typedef void* (*AllocFn_14029DB30)(Allocator_14029DB30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14029DB30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14029DB30 pfnAlloc;             // 0x08
};
struct Allocator_14029DB30
{
    AllocatorVtbl_14029DB30* pVtbl;         // 0x00
};

struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08
};
struct Node_14029DB30
{
    Node_14029DB30* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_14029DB30 tValue;               // 0x0C
};
struct Entry_14029DB30
{
    unsigned int nKey;                      // 0x00
    Value12_14029DB30 tValue;               // 0x04
};
struct HashSet_14029DB30 : UIntHashTable_14007C1C0
{
    struct InsertResult_14029DB30 sub_000000014029DB30(const Entry_14029DB30& tEntry);
};
struct Iterator_14029DB30
{
    Iterator_14029DB30(UIntHashNode_14007C1C0* pN, UIntHashNode_14007C1C0** ppB, UIntHashNode_14007C1C0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_14029DB30
{
    InsertResult_14029DB30(const Iterator_14029DB30& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14029DB30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

static inline unsigned long long Hash_14029DB30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Copies the entry (a key and a 12-byte value) into the hash map if its key isn't there, allocating the buckets on first use and doubling them
// when the map gets too full; returns where the key is and whether it was inserted.
// 0x000000014029DB30
InsertResult_14029DB30 HashSet_14029DB30::sub_000000014029DB30(const Entry_14029DB30& tEntry)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    UIntHashNode_14007C1C0** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14007C1C0** ppBucket = &ppTable[Hash_14029DB30(nKey) & (nCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_14029DB30(Iterator_14029DB30(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_14029DB30* pAllocator = (Allocator_14029DB30*)sub_0000000140B3AC60();
    AllocFn_14029DB30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14029DB30* pNode = (Node_14029DB30*)pfnAlloc(pAllocator, sizeof(Node_14029DB30), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    auto& tSub = pNode->tValue;
    tSub.n0 = tEntry.tValue.n0;
    tSub.n4 = tEntry.tValue.n4;
    tSub.n6 = tEntry.tValue.n6;
    tSub.n8 = tEntry.tValue.n8;
    *ppSlot = (UIntHashNode_14007C1C0*)pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140086C30(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_14029DB30(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14029DB30(Iterator_14029DB30((UIntHashNode_14007C1C0*)pNode, ppBucket, ppBuckets + nBucketCount), true);
}
