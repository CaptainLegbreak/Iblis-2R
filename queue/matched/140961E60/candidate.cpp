// The unsigned-keyed hash map's emplace for 16-byte values: builds the node first, then frees it again when the key
// is already there; otherwise links it in, doubling the buckets when the map gets too full.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140961E60;
struct AllocatorVtbl_140961E60
{
    void* pfnSlot0;                                                                                             // 0x00
    void* (*pfnAlloc)(Allocator_140961E60* pThis, unsigned long long nSize, unsigned long long nAlignment);    // 0x08
    void* apSlots10[2];                                                                                         // 0x10
    void (*pfnFree)(Allocator_140961E60* pThis, void* pMemory);                                                // 0x20
};
struct Allocator_140961E60
{
    AllocatorVtbl_140961E60* pVtbl;         // 0x00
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
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

struct Value16_140961E60
{
    unsigned long long a[2];
};
struct Node_140961E60 : UIntHashNode_14008B260
{
    Value16_140961E60 tValue;               // +0x10
};
struct Entry_140961E60
{
    unsigned int nKey;                      // 0x00
    Value16_140961E60 tValue;               // 0x08
};

static inline unsigned long long Hash_1410ECA30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Iterator_1410ECA30
{
    Iterator_1410ECA30(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410ECA30
{
    InsertResult_1410ECA30(const Iterator_1410ECA30& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1410ECA30 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct Map_140961E60 : UIntHashTable_14008B260
{
    InsertResult_1410ECA30 sub_0000000140961E60(const Entry_140961E60& tEntry);
};

// 0x0000000140961E60
InsertResult_1410ECA30 Map_140961E60::sub_0000000140961E60(const Entry_140961E60& tEntry)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    Allocator_140961E60* pAllocator = (Allocator_140961E60*)sub_0000000140BB4BD0();
    void* (*pfnAlloc)(Allocator_140961E60*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
    Node_140961E60* pNode = (Node_140961E60*)pfnAlloc(pAllocator, sizeof(Node_140961E60), 0x10);
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(pNode->pNext) volatile*)&pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    pNode->tValue = tEntry.tValue;
    unsigned int nKey = pNode->nKey;
    UIntHashNode_14008B260** ppBucket = &ppBuckets[Hash_1410ECA30(nKey) & (nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* p = *ppSlot; p; p = *ppSlot)
    {
        if (nKey == p->nKey)
            break;
        ppSlot = &p->pNext;
    }
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (pFound)
    {
        Allocator_140961E60* pFree = (Allocator_140961E60*)sub_0000000140BB4BD0();
        pFree->pVtbl->pfnFree(pFree, pNode);
        return InsertResult_1410ECA30(Iterator_1410ECA30(pFound, ppBucket, ppBuckets + nBucketCount), false);
    }
    pNode->pNext = pFound;
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140097280(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1410ECA30(pNode->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410ECA30(Iterator_1410ECA30(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
