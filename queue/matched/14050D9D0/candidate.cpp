struct IAllocator_14050D9D0;
IAllocator_14050D9D0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_14050D9D0;
typedef void* (*AllocFn_14050D9D0)(AllocatorRaw_14050D9D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14050D9D0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14050D9D0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_14050D9D0
{
    AllocatorVtbl_14050D9D0* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Triple_14050D9D0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pThird;                           // 0x10
};

struct Node_14050D9D0
{
    Node_14050D9D0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Triple_14050D9D0 tValue;                  // 0x10
};

static inline unsigned long long Hash_14050D9D0(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_14050D9D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14050D9D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Triple_14050D9D0* sub_000000014050D9D0(const unsigned long long& nKeyRef);
};

// Returns the three-pointer value for the key, adding an empty one at the front of its bucket if the key is new.
// 0x000000014050D9D0
Triple_14050D9D0* Map_14050D9D0::sub_000000014050D9D0(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_14050D9D0** ppBucket = &ppBuckets[Hash_14050D9D0(nKeyRef) & (nBucketCount - 1)];
    Node_14050D9D0** ppSlot = ppBucket;
    for (Node_14050D9D0* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_14050D9D0* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_14050D9D0* pAllocator = (AllocatorRaw_14050D9D0*)sub_0000000140B3AC60();
        AllocFn_14050D9D0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_14050D9D0*)pfnAlloc(pAllocator, sizeof(Node_14050D9D0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        pNode->tValue.pThird = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
