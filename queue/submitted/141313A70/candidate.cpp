struct IAllocator_141313A70;
IAllocator_141313A70* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141313A70;
typedef void* (*AllocFn_141313A70)(AllocatorRaw_141313A70* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141313A70
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141313A70 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141313A70
{
    AllocatorVtbl_141313A70* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Node_141313A70
{
    Node_141313A70* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_141313A70
{
    Iterator_141313A70(Node_141313A70* pN, Node_141313A70** ppB, Node_141313A70** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_141313A70* pNode;                  // 0x00
    Node_141313A70** ppBucket;              // 0x08
    Node_141313A70** ppEnd;                 // 0x10
};

struct InsertResult_141313A70
{
    InsertResult_141313A70(const Iterator_141313A70& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_141313A70 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_141313A70(const unsigned long long& nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Set_141313A70
{
    unsigned long long nBucketCount;        // 0x00
    Node_141313A70** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_141313A70 sub_0000000141313A70(const unsigned long long& nKeyRef);
};

// Inserts the key into the set if it isn't there, allocating the buckets on first use and growing the table when it
// gets too full; returns where the key is and whether it was inserted.
// 0x0000000141313A70
InsertResult_141313A70 Set_141313A70::sub_0000000141313A70(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    unsigned long long nKey = nKeyRef;
    unsigned long long nCount = nBucketCount;
    Node_141313A70** ppBucket = &ppBuckets[Hash_141313A70(nKey) & (nCount - 1)];
    Node_141313A70** ppSlot = ppBucket;
    for (Node_141313A70* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_141313A70(Iterator_141313A70(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    AllocatorRaw_141313A70* pAllocator = (AllocatorRaw_141313A70*)sub_0000000140BB4BD0();
    AllocFn_141313A70 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141313A70* pNode = (Node_141313A70*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_141313A70(nKeyRef) & (nBucketCount - 1)];
    }
    return InsertResult_141313A70(Iterator_141313A70(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
