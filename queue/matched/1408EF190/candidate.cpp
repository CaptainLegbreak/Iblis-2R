// The unsigned-keyed hash map's emplace for 16-byte values: builds the node first, then frees it again when the key
// is already there; otherwise links it in, doubling the buckets when the map gets too full.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1408EF190;
struct AllocatorVtbl_1408EF190
{
    void* pfnSlot0;                                                                                             // 0x00
    void* (*pfnAlloc)(Allocator_1408EF190* pThis, unsigned long long nSize, unsigned long long nAlignment);    // 0x08
    void* apSlots10[2];                                                                                         // 0x10
    void (*pfnFree)(Allocator_1408EF190* pThis, void* pMemory);                                                // 0x20
};
struct Allocator_1408EF190
{
    AllocatorVtbl_1408EF190* pVtbl;         // 0x00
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
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

struct Value16_1408EF190
{
    unsigned long long a[2];
};
struct Node_1408EF190 : UIntHashNode_14007C1C0
{
    Value16_1408EF190 tValue;               // +0x10
};
struct Entry_1408EF190
{
    unsigned int nKey;                      // 0x00
    Value16_1408EF190 tValue;               // 0x08
};

static inline unsigned long long Hash_141068750(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Iterator_141068750
{
    Iterator_141068750(UIntHashNode_14007C1C0* pN, UIntHashNode_14007C1C0** ppB, UIntHashNode_14007C1C0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_141068750
{
    InsertResult_141068750(const Iterator_141068750& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_141068750 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct Map_1408EF190 : UIntHashTable_14007C1C0
{
    InsertResult_141068750 sub_00000001408EF190(const Entry_1408EF190& tEntry);
};

// 0x00000001408EF190
InsertResult_141068750 Map_1408EF190::sub_00000001408EF190(const Entry_1408EF190& tEntry)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    Allocator_1408EF190* pAllocator = (Allocator_1408EF190*)sub_0000000140B3AC60();
    void* (*pfnAlloc)(Allocator_1408EF190*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
    Node_1408EF190* pNode = (Node_1408EF190*)pfnAlloc(pAllocator, sizeof(Node_1408EF190), 0x10);
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pNode->pNext) volatile*)&pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    pNode->tValue = tEntry.tValue;
    unsigned int nKey = pNode->nKey;
    UIntHashNode_14007C1C0** ppBucket = &ppBuckets[Hash_141068750(nKey) & (nBucketCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* p = *ppSlot; p; p = *ppSlot)
    {
        if (nKey == p->nKey)
            break;
        ppSlot = &p->pNext;
    }
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (pFound)
    {
        Allocator_1408EF190* pFree = (Allocator_1408EF190*)sub_0000000140B3AC60();
        pFree->pVtbl->pfnFree(pFree, pNode);
        return InsertResult_141068750(Iterator_141068750(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = pFound;
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140086C30(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_141068750(pNode->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_141068750(Iterator_141068750(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
