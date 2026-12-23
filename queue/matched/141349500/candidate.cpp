struct IAllocator_141349500;
IAllocator_141349500* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141349500;
typedef void* (*AllocFn_141349500)(AllocatorRaw_141349500* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141349500
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141349500 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141349500
{
    AllocatorVtbl_141349500* pVtbl;         // 0x00
};

struct U64HashTable_14134A150;
void sub_000000014134A150(U64HashTable_14134A150* pMap, unsigned long long nRequested);   // 0x000000014134A150

struct Pair_141349500
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Node_141349500
{
    Node_141349500* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_141349500 tValue;                  // 0x10
};

static inline unsigned long long Hash_141349500(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_141349500
{
    unsigned long long nBucketCount;        // 0x00
    Node_141349500** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_141349500* sub_0000000141349500(const unsigned long long& nKeyRef);
};

// Returns the pointer pair for the key, adding an empty one at the front of its bucket if the key is new.
// 0x0000000141349500
Pair_141349500* Map_141349500::sub_0000000141349500(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_000000014134A150((U64HashTable_14134A150*)this, nBucketCount);
    Node_141349500** ppBucket = &ppBuckets[Hash_141349500(nKeyRef) & (nBucketCount - 1)];
    Node_141349500** ppSlot = ppBucket;
    for (Node_141349500* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_141349500* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_141349500* pAllocator = (AllocatorRaw_141349500*)sub_0000000140BB4BD0();
        AllocFn_141349500 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_141349500*)pfnAlloc(pAllocator, sizeof(Node_141349500), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_000000014134A150((U64HashTable_14134A150*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
