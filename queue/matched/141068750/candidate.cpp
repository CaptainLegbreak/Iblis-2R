struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_141068750;
typedef void* (*AllocFn_141068750)(Allocator_141068750* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141068750
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141068750 pfnAlloc;             // 0x08
};
struct Allocator_141068750
{
    AllocatorVtbl_141068750* pVtbl;         // 0x00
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
struct Node_141068750 : UIntHashNode_14007C1C0
{
    unsigned long long aPayload[5];         // 0x10, moved by 0x1400660D0
};
struct Entry_141068750
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
struct HashSet_141068750 : UIntHashTable_14007C1C0
{
    struct InsertResult_141068750 sub_0000000141068750(Entry_141068750& tEntry);
};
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

void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

static inline unsigned long long Hash_141068750(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Moves the entry into the hash map if its key isn't there, allocating the buckets on first use and doubling them
// when the map gets too full; returns where the key is and whether it was inserted.
// 0x0000000141068750
InsertResult_141068750 HashSet_141068750::sub_0000000141068750(Entry_141068750& tEntry)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    UIntHashNode_14007C1C0** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14007C1C0** ppBucket = &ppTable[Hash_141068750(nKey) & (nCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_141068750(Iterator_141068750(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_141068750* pAllocator = (Allocator_141068750*)sub_0000000140B3AC60();
    AllocFn_141068750 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141068750* pNode = (Node_141068750*)pfnAlloc(pAllocator, sizeof(Node_141068750), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    sub_00000001400660D0(pNode->aPayload, tEntry.aPayload);
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140086C30(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_141068750(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_141068750(Iterator_141068750(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
