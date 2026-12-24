struct IAllocator_1412C2720;
IAllocator_1412C2720* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1412C2720;
typedef void* (*AllocFn_1412C2720)(AllocatorRaw_1412C2720* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1412C2720
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1412C2720 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1412C2720
{
    AllocatorVtbl_1412C2720* pVtbl;         // 0x00
};

struct U64HashTable_1412C3370;
void sub_00000001412C3370(U64HashTable_1412C3370* pMap, unsigned long long nRequested);   // 0x00000001412C3370

struct Pair_1412C2720
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Node_1412C2720
{
    Node_1412C2720* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_1412C2720 tValue;                  // 0x10
};

static inline unsigned long long Hash_1412C2720(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1412C2720
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412C2720** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_1412C2720* sub_00000001412C2720(const unsigned long long& nKeyRef);
};

// Returns the pointer pair for the key, adding an empty one at the front of its bucket if the key is new.
// 0x00000001412C2720
Pair_1412C2720* Map_1412C2720::sub_00000001412C2720(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001412C3370((U64HashTable_1412C3370*)this, nBucketCount);
    Node_1412C2720** ppBucket = &ppBuckets[Hash_1412C2720(nKeyRef) & (nBucketCount - 1)];
    Node_1412C2720** ppSlot = ppBucket;
    for (Node_1412C2720* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1412C2720* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1412C2720* pAllocator = (AllocatorRaw_1412C2720*)sub_0000000140B3AC60();
        AllocFn_1412C2720 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1412C2720*)pfnAlloc(pAllocator, sizeof(Node_1412C2720), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001412C3370((U64HashTable_1412C3370*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
