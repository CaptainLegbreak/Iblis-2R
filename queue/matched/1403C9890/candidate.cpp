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
struct sub_00000001407BBDA0_Object;
void sub_00000001403C9A10(IdentityHashTable_C9A10* pMap, unsigned long long nRequested);   // 0x00000001403C9A10

struct Iterator_1403C9890
{
    Iterator_1403C9890(IdentityHashNode_C9A10* pN, IdentityHashNode_C9A10** ppB, IdentityHashNode_C9A10** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    IdentityHashNode_C9A10* pNode;                  // 0x00
    IdentityHashNode_C9A10** ppBucket;              // 0x08
    IdentityHashNode_C9A10** ppEnd;                 // 0x10
};
struct InsertResult_1403C9890
{
    InsertResult_1403C9890(const Iterator_1403C9890& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_1403C9890 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

struct IdentityHashSet_1403C9890 : IdentityHashTable_C9A10
{
    InsertResult_1403C9890 sub_00000001403C9890(const unsigned int& nKey);
};

// Inserts the key into the identity-hashed set if it isn't there, allocating the buckets on first use and doubling
// them when the load factor is exceeded; returns where the key is and whether it was inserted.
// 0x00000001403C9890
InsertResult_1403C9890 IdentityHashSet_1403C9890::sub_00000001403C9890(const unsigned int& nKeyRef)
{
    unsigned long long nKey = nKeyRef;
    if (!ppBuckets)
        sub_00000001403C9A10((IdentityHashTable_C9A10*)((sub_00000001407BBDA0_Object*)this), nBucketCount);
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
        return InsertResult_1403C9890(Iterator_1403C9890(*ppSlot, ppBucket, ppBuckets + nCount), false);
    Allocator_140097B70* pAllocator = (Allocator_140097B70*)sub_0000000140BB4BD0();
    AllocFn_140097B70 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    IdentityHashNode_C9A10* pNode = (IdentityHashNode_C9A10*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001403C9A10((IdentityHashTable_C9A10*)((sub_00000001407BBDA0_Object*)this), nBucketCount * 2);
        ppBucket = &ppBuckets[nKey & (nBucketCount - 1)];
    }
    return InsertResult_1403C9890(Iterator_1403C9890(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
