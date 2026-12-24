struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1410791C0;
typedef void* (*AllocFn_1410791C0)(Allocator_1410791C0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410791C0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410791C0 pfnAlloc;             // 0x08
};
struct Allocator_1410791C0
{
    AllocatorVtbl_1410791C0* pVtbl;         // 0x00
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
struct Node_1410791C0 : UIntHashNode_14007C1C0
{
    unsigned long long aPayload[5];         // 0x10, copied by 0x14007FF80
};
struct Entry_1410791C0
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
struct HashSet_1410791C0 : UIntHashTable_14007C1C0
{
    struct InsertResult_1410791C0 sub_00000001410791C0(const Entry_1410791C0& tEntry);
};
struct Iterator_1410791C0
{
    Iterator_1410791C0(UIntHashNode_14007C1C0* pN, UIntHashNode_14007C1C0** ppB, UIntHashNode_14007C1C0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_1410791C0
{
    InsertResult_1410791C0(const Iterator_1410791C0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1410791C0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

static inline unsigned long long Hash_1410791C0(unsigned int nKey)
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
// 0x00000001410791C0
InsertResult_1410791C0 HashSet_1410791C0::sub_00000001410791C0(const Entry_1410791C0& tEntry)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    UIntHashNode_14007C1C0** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14007C1C0** ppBucket = &ppTable[Hash_1410791C0(nKey) & (nCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_1410791C0(Iterator_1410791C0(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_1410791C0* pAllocator = (Allocator_1410791C0*)sub_0000000140B3AC60();
    AllocFn_1410791C0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1410791C0* pNode = (Node_1410791C0*)pfnAlloc(pAllocator, sizeof(Node_1410791C0), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    pNode->aPayload[0] = 1;
    sub_000000014007FF80(pNode->aPayload, tEntry.aPayload);
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140086C30(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1410791C0(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410791C0(Iterator_1410791C0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
