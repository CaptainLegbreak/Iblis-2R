struct IAllocator_140D5EF60;
IAllocator_140D5EF60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_140D5EF60;
typedef void* (*AllocFn_140D5EF60)(AllocatorRaw_140D5EF60* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140D5EF60
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140D5EF60 pfnAlloc;             // 0x08
};
struct AllocatorRaw_140D5EF60
{
    AllocatorVtbl_140D5EF60* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Pair_140D5EF60
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Node_140D5EF60
{
    Node_140D5EF60* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_140D5EF60 tValue;                  // 0x10
};

static inline unsigned long long Hash_140D5EF60(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_140D5EF60
{
    unsigned long long nBucketCount;        // 0x00
    Node_140D5EF60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_140D5EF60* sub_0000000140D5EF60(const unsigned long long& nKeyRef);
};

// Returns the pointer pair for the key, adding an empty one at the front of its bucket if the key is new.
// 0x0000000140D5EF60
Pair_140D5EF60* Map_140D5EF60::sub_0000000140D5EF60(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    Node_140D5EF60** ppBucket = &ppBuckets[Hash_140D5EF60(nKeyRef) & (nBucketCount - 1)];
    Node_140D5EF60** ppSlot = ppBucket;
    for (Node_140D5EF60* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_140D5EF60* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_140D5EF60* pAllocator = (AllocatorRaw_140D5EF60*)sub_0000000140BB4BD0();
        AllocFn_140D5EF60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_140D5EF60*)pfnAlloc(pAllocator, sizeof(Node_140D5EF60), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
