struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_140087520;
typedef void* (*AllocFn_140087520)(Allocator_140087520* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140087520
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140087520 pfnAlloc;             // 0x08
};
struct Allocator_140087520
{
    AllocatorVtbl_140087520* pVtbl;         // 0x00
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
struct Hash_14054D2D0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct HashSet_140087520 : UIntHashTable_14007C1C0
{
    struct InsertResult_140087520 sub_0000000140087520(const unsigned int& nKey);
};
struct Iterator_140087520
{
    Iterator_140087520(UIntHashNode_14007C1C0* pN, UIntHashNode_14007C1C0** ppB, UIntHashNode_14007C1C0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14007C1C0* pNode;                  // 0x00
    UIntHashNode_14007C1C0** ppBucket;              // 0x08
    UIntHashNode_14007C1C0** ppEnd;                 // 0x10
};
struct InsertResult_140087520
{
    InsertResult_140087520(const Iterator_140087520& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_140087520 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30
bool sub_0000000140087710(UIntHashTable_14007C1C0* pHash);   // 0x0000000140087710

static inline unsigned long long Hash_140087520(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

// Inserts the key into the hash set if it isn't there, allocating the buckets on first use and growing the table
// when it gets too full; returns where the key is and whether it was inserted.
// 0x0000000140087520
InsertResult_140087520 HashSet_140087520::sub_0000000140087520(const unsigned int& nKeyRef)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    UIntHashNode_14007C1C0** ppTable = ppBuckets;
    unsigned int nKey = nKeyRef;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14007C1C0** ppBucket = &ppTable[Hash_140087520(nKey) & (nCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_140087520(Iterator_140087520(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    Allocator_140087520* pAllocator = (Allocator_140087520*)sub_0000000140B3AC60();
    AllocFn_140087520 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    UIntHashNode_14007C1C0* pNode = (UIntHashNode_14007C1C0*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if (sub_0000000140087710((UIntHashTable_14007C1C0*)((Hash_14054D2D0*)this)))
        ppBucket = &ppBuckets[Hash_140087520(nKeyRef) & (nBucketCount - 1)];
    return InsertResult_140087520(Iterator_140087520(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
