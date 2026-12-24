struct IAllocator_14128D4E0;
IAllocator_14128D4E0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_14128D4E0;
typedef void* (*AllocFn_14128D4E0)(AllocatorRaw_14128D4E0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14128D4E0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14128D4E0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_14128D4E0
{
    AllocatorVtbl_14128D4E0* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

struct Node_14128D4E0
{
    Node_14128D4E0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_14128D4E0
{
    Iterator_14128D4E0(Node_14128D4E0* pN, Node_14128D4E0** ppB, Node_14128D4E0** ppE) : pNode(pN), ppBucket(ppB), ppEnd(ppE) {}
    Node_14128D4E0* pNode;                  // 0x00
    Node_14128D4E0** ppBucket;              // 0x08
    Node_14128D4E0** ppEnd;                 // 0x10
};

struct InsertResult_14128D4E0
{
    InsertResult_14128D4E0(const Iterator_14128D4E0& it, bool b) : tIt(it), bInserted(b) {}
    Iterator_14128D4E0 tIt;                 // 0x00
    bool bInserted;                         // 0x18
};

static inline unsigned long long Hash_14128D4E0(const unsigned long long& nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Set_14128D4E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14128D4E0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14128D4E0 sub_000000014128D4E0(const unsigned long long& nKeyRef);
};

// Inserts the key into the set if it isn't there, allocating the buckets on first use and growing the table when it
// gets too full; returns where the key is and whether it was inserted.
// 0x000000014128D4E0
InsertResult_14128D4E0 Set_14128D4E0::sub_000000014128D4E0(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    unsigned long long nKey = nKeyRef;
    unsigned long long nCount = nBucketCount;
    Node_14128D4E0** ppBucket = &ppBuckets[Hash_14128D4E0(nKey) & (nCount - 1)];
    Node_14128D4E0** ppSlot = ppBucket;
    for (Node_14128D4E0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
    {
        return InsertResult_14128D4E0(Iterator_14128D4E0(*ppSlot, ppBucket, ppBuckets + nCount), false);
    }
    AllocatorRaw_14128D4E0* pAllocator = (AllocatorRaw_14128D4E0*)sub_0000000140B3AC60();
    AllocFn_14128D4E0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_14128D4E0* pNode = (Node_14128D4E0*)pfnAlloc(pAllocator, 0x10, 0x10);
    pNode->pNext = nullptr;
    pNode->nKey = nKeyRef;
    *ppSlot = pNode;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
        ppBucket = &ppBuckets[Hash_14128D4E0(nKeyRef) & (nBucketCount - 1)];
    }
    return InsertResult_14128D4E0(Iterator_14128D4E0(pNode, ppBucket, ppBuckets + nBucketCount), true);
}
