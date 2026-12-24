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

struct IdentityHashNode_C9A10
{
    IdentityHashNode_C9A10* pNext;                          // +0x00
    unsigned nKey;                                        // +0x08
};

struct IdentityHashTable_C9A10
{
    unsigned long long nBucketCount;                   // +0x00
    IdentityHashNode_C9A10** ppBuckets;                     // +0x08
    unsigned long long nSize;                          // +0x10
    float fMaxLoadFactor;                              // +0x18
};
struct sub_000000014074BF80_Object;
void sub_000000014037DD60(IdentityHashTable_C9A10* pMap, unsigned long long nRequested);   // 0x000000014037DD60

struct Iterator_14037DBE0
{
    Iterator_14037DBE0(IdentityHashNode_C9A10* pN, IdentityHashNode_C9A10** ppB, IdentityHashNode_C9A10** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    IdentityHashNode_C9A10* pNode;                  // 0x00
    IdentityHashNode_C9A10** ppBucket;              // 0x08
    IdentityHashNode_C9A10** ppEnd;                 // 0x10
};
struct InsertResult_14037DBE0
{
    InsertResult_14037DBE0(const Iterator_14037DBE0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14037DBE0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct IdentityHashSet_14037DBE0 : IdentityHashTable_C9A10
{
    InsertResult_14037DBE0 sub_000000014037DBE0(const unsigned int& nKey);
};

// Inserts the key into the identity-hashed set if it isn't there, allocating the buckets on first use and doubling
// them when the load factor is exceeded; returns where the key is and whether it was inserted.
// 0x000000014037DBE0
InsertResult_14037DBE0 IdentityHashSet_14037DBE0::sub_000000014037DBE0(const unsigned int& nKeyRef)
{
    unsigned long long nKey = nKeyRef;
    if (!ppBuckets)
        sub_000000014037DD60((IdentityHashTable_C9A10*)((sub_000000014074BF80_Object*)this), nBucketCount);
    unsigned long long nCount = nBucketCount;
    IdentityHashNode_C9A10** ppBucket = &ppBuckets[nKey & (nCount - 1)];
    IdentityHashNode_C9A10** ppSlot = ppBucket;
    for (IdentityHashNode_C9A10* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKeyRef == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        return InsertResult_14037DBE0(Iterator_14037DBE0(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_140087520* pAllocator = (Allocator_140087520*)sub_0000000140B3AC60();
    AllocFn_140087520 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    IdentityHashNode_C9A10* pNode = (IdentityHashNode_C9A10*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_000000014037DD60((IdentityHashTable_C9A10*)((sub_000000014074BF80_Object*)this), nBucketCount * 2);
        ppBucket = &ppBuckets[nKey & (nBucketCount - 1)];
    }
    return InsertResult_14037DBE0(Iterator_14037DBE0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
