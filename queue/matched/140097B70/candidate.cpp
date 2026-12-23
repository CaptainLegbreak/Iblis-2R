struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140097B70;
typedef void* (*AllocFn_140097B70)(Allocator_140097B70* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140097B70
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140097B70 pfnAlloc;             // 0x08
};
struct Allocator_140097B70
{
    AllocatorVtbl_140097B70* pVtbl;         // 0x00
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
struct Hash_1405BBDA0
{
    unsigned long long nBuckets;            // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct HashSet_140097B70 : UIntHashTable_14008B260
{
    struct InsertResult_140097B70 sub_0000000140097B70(const unsigned int& nKey);
};
struct Iterator_140097B70
{
    Iterator_140097B70(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_140097B70
{
    InsertResult_140097B70(const Iterator_140097B70& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_140097B70 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280
bool sub_0000000140097D60(UIntHashTable_14008B260* pHash);   // 0x0000000140097D60

static inline unsigned long long Hash_140097B70(unsigned int nKey)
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
// 0x0000000140097B70
InsertResult_140097B70 HashSet_140097B70::sub_0000000140097B70(const unsigned int& nKeyRef)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    UIntHashNode_14008B260** ppTable = ppBuckets;
    unsigned int nKey = nKeyRef;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14008B260** ppBucket = &ppTable[Hash_140097B70(nKey) & (nCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_140097B70(Iterator_140097B70(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    Allocator_140097B70* pAllocator = (Allocator_140097B70*)sub_0000000140BB4BD0();
    AllocFn_140097B70 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    UIntHashNode_14008B260* pNode = (UIntHashNode_14008B260*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if (sub_0000000140097D60((UIntHashTable_14008B260*)((Hash_1405BBDA0*)this)))
        ppBucket = &ppBuckets[Hash_140097B70(nKeyRef) & (nBucketCount - 1)];
    return InsertResult_140097B70(Iterator_140097B70(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
