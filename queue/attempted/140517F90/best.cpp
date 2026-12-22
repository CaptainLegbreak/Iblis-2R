struct IAllocator_140517F90;
IAllocator_140517F90* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_140517F90;
typedef void* (*AllocFn_140517F90)(AllocatorRaw_140517F90* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140517F90
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140517F90 pfnAlloc;             // 0x08
};
struct AllocatorRaw_140517F90
{
    AllocatorVtbl_140517F90* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Pair_140517F90
{
    int nFirst;                             // 0x00
    void* pSecond;                          // 0x08
};

struct Node_140517F90
{
    Node_140517F90* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Pair_140517F90 tValue;                  // 0x10
};

static inline unsigned long long Hash_140517F90(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_140517F90
{
    unsigned long long nBucketCount;        // 0x00
    Node_140517F90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Pair_140517F90* sub_0000000140517F90(const unsigned long long& nKeyRef);
};

// Returns the int-and-pointer pair for the key, adding an empty one at the front of its bucket if the key is new.
// 0x0000000140517F90
Pair_140517F90* Map_140517F90::sub_0000000140517F90(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    Node_140517F90** ppBucket = &ppBuckets[Hash_140517F90(nKeyRef) & (nBucketCount - 1)];
    Node_140517F90** ppSlot = ppBucket;
    for (Node_140517F90* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_140517F90* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_140517F90* pAllocator = (AllocatorRaw_140517F90*)sub_0000000140BB4BD0();
        AllocFn_140517F90 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_140517F90*)pfnAlloc(pAllocator, sizeof(Node_140517F90), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.nFirst = 0;
        pNode->tValue.pSecond = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
