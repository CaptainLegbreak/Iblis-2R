struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410FD660;
typedef void* (*AllocFn_1410FD660)(Allocator_1410FD660* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410FD660
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410FD660 pfnAlloc;             // 0x08
};
struct Allocator_1410FD660
{
    AllocatorVtbl_1410FD660* pVtbl;         // 0x00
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
struct Node_1410FD660 : UIntHashNode_14008B260
{
    unsigned long long aPayload[5];         // 0x10, copied by 0x14008F8C0
};
struct Entry_1410FD660
{
    unsigned int nKey;                      // 0x00
    unsigned long long aPayload[5];         // 0x08
};
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
struct HashSet_1410FD660 : UIntHashTable_14008B260
{
    struct InsertResult_1410FD660 sub_00000001410FD660(const Entry_1410FD660& tEntry);
};
struct Iterator_1410FD660
{
    Iterator_1410FD660(UIntHashNode_14008B260* pN, UIntHashNode_14008B260** ppB, UIntHashNode_14008B260** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    UIntHashNode_14008B260* pNode;                  // 0x00
    UIntHashNode_14008B260** ppBucket;              // 0x08
    UIntHashNode_14008B260** ppEnd;                 // 0x10
};
struct InsertResult_1410FD660
{
    InsertResult_1410FD660(const Iterator_1410FD660& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1410FD660 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

static inline unsigned long long Hash_1410FD660(unsigned int nKey)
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
// 0x00000001410FD660
InsertResult_1410FD660 HashSet_1410FD660::sub_00000001410FD660(const Entry_1410FD660& tEntry)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    UIntHashNode_14008B260** ppTable = ppBuckets;
    unsigned int nKey = tEntry.nKey;
    unsigned long long nCount = nBucketCount;
    UIntHashNode_14008B260** ppBucket = &ppTable[Hash_1410FD660(nKey) & (nCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_1410FD660(Iterator_1410FD660(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_1410FD660* pAllocator = (Allocator_1410FD660*)sub_0000000140BB4BD0();
    AllocFn_1410FD660 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_1410FD660* pNode = (Node_1410FD660*)pfnAlloc(pAllocator, sizeof(Node_1410FD660), 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = tEntry.nKey;
    pNode->aPayload[0] = 1;
    sub_000000014008F8C0(pNode->aPayload, tEntry.aPayload);
    *ppSlot = pNode;
    ++nSize;
    if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
    {
        sub_0000000140097280(this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_1410FD660(tEntry.nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410FD660(Iterator_1410FD660(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
