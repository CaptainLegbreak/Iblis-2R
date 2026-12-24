struct IAllocator_140CDAD00;
IAllocator_140CDAD00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_140CDAD00;
typedef void* (*AllocFn_140CDAD00)(AllocatorRaw_140CDAD00* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140CDAD00
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140CDAD00 pfnAlloc;             // 0x08
};
struct AllocatorRaw_140CDAD00
{
    AllocatorVtbl_140CDAD00* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pMap, unsigned long long nRequested);   // 0x00000001400DD330

struct Pair_140CDAD00
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Node_140CDAD00
{
    Node_140CDAD00* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_140CDAD00 tValue;                  // 0x10
};

static inline unsigned long long Hash_140CDAD00(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_140CDAD00
{
    unsigned long long nBucketCount;        // 0x00
    Node_140CDAD00** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_140CDAD00* sub_0000000140CDAD00(const unsigned long long& nKeyRef);
};

// Returns the pointer pair for the key, adding an empty one at the front of its bucket if the key is new.
// 0x0000000140CDAD00
Pair_140CDAD00* Map_140CDAD00::sub_0000000140CDAD00(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_140CDAD00** ppBucket = &ppBuckets[Hash_140CDAD00(nKeyRef) & (nBucketCount - 1)];
    Node_140CDAD00** ppSlot = ppBucket;
    for (Node_140CDAD00* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_140CDAD00* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_140CDAD00* pAllocator = (AllocatorRaw_140CDAD00*)sub_0000000140B3AC60();
        AllocFn_140CDAD00 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_140CDAD00*)pfnAlloc(pAllocator, sizeof(Node_140CDAD00), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
