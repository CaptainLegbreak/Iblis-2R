struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1402DF900;
typedef void* (*AllocFn_1402DF900)(Allocator_1402DF900* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1402DF900
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1402DF900 pfnAlloc;             // 0x08
};
struct Allocator_1402DF900
{
    AllocatorVtbl_1402DF900* pVtbl;         // 0x00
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
struct Value12_1402DF900
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08
};
struct Node_1402DF900
{
    Node_1402DF900* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_1402DF900 tValue;               // 0x0C
};
struct Entry_1402DF900
{
    unsigned int nKey;                      // 0x00
    Value12_1402DF900 tValue;               // 0x04
};
struct HashSet_1402DF900 : UIntHashTable_14008B260
{
    struct InsertResult_1402DF900 sub_00000001402DF900(const Entry_1402DF900& tEntry);
};
struct Iterator_1402DF900
{
    Iterator_1402DF900(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1402DF900
{
    InsertResult_1402DF900(const Iterator_1402DF900& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1402DF900 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

static inline unsigned long long Hash_1402DF900(unsigned int nKey)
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
// 0x00000001402DF900
InsertResult_1402DF900 HashSet_1402DF900::sub_00000001402DF900(const Entry_1402DF900& tEntry)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    UIntHashNode_14008B260** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14008B260** ppBucket = &ppTable[Hash_1402DF900(nKey) & (nCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_1402DF900(Iterator_1402DF900(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_1402DF900* pAllocator = (Allocator_1402DF900*)sub_0000000140BB4BD0();
    AllocFn_1402DF900 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1402DF900* pNode = (Node_1402DF900*)pfnAlloc(pAllocator, sizeof(Node_1402DF900), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    pNode->tValue.n0 = tEntry.tValue.n0;
    pNode->tValue.n4 = tEntry.tValue.n4;
    pNode->tValue.n6 = tEntry.tValue.n6;
    pNode->tValue.n8 = tEntry.tValue.n8;
    *ppSlot = (UIntHashNode_14008B260*)pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140097280(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1402DF900(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1402DF900(Iterator_1402DF900((UIntHashNode_14008B260*)pNode, ppBucket, ppBuckets + nBucketCount), true);
}
