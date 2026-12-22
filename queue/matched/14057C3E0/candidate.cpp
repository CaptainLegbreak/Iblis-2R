struct IAllocator_14057C3E0;
IAllocator_14057C3E0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_14057C3E0;
typedef void* (*AllocFn_14057C3E0)(AllocatorRaw_14057C3E0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14057C3E0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14057C3E0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_14057C3E0
{
    AllocatorVtbl_14057C3E0* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Triple_14057C3E0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pThird;                           // 0x10
};

struct Node_14057C3E0
{
    Node_14057C3E0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Triple_14057C3E0 tValue;                  // 0x10
};

static inline unsigned long long Hash_14057C3E0(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_14057C3E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_14057C3E0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Triple_14057C3E0* sub_000000014057C3E0(const unsigned long long& nKeyRef);
};

// Returns the three-pointer value for the key, adding an empty one at the front of its bucket if the key is new.
// 0x000000014057C3E0
Triple_14057C3E0* Map_14057C3E0::sub_000000014057C3E0(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    Node_14057C3E0** ppBucket = &ppBuckets[Hash_14057C3E0(nKeyRef) & (nBucketCount - 1)];
    Node_14057C3E0** ppSlot = ppBucket;
    for (Node_14057C3E0* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_14057C3E0* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_14057C3E0* pAllocator = (AllocatorRaw_14057C3E0*)sub_0000000140BB4BD0();
        AllocFn_14057C3E0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_14057C3E0*)pfnAlloc(pAllocator, sizeof(Node_14057C3E0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.pFirst = nullptr;
        pNode->tValue.pSecond = nullptr;
        pNode->tValue.pThird = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
