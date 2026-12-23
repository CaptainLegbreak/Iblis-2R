struct IAllocator_1403CEE60;
IAllocator_1403CEE60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1403CEE60;
typedef void* (*AllocFn_1403CEE60)(AllocatorRaw_1403CEE60* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1403CEE60
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1403CEE60 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1403CEE60
{
    AllocatorVtbl_1403CEE60* pVtbl;         // 0x00
};

struct sub_000000014098D230_Object;
void sub_00000001400F9220(sub_000000014098D230_Object* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Node_1403CEE60
{
    Node_1403CEE60* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

static inline unsigned long long Hash_1403CEE60(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1403CEE60
{
    unsigned long long nBucketCount;        // 0x00
    Node_1403CEE60** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void** sub_00000001403CEE60(const unsigned long long& nKeyRef);
};

// Returns the pointer slot for the key, adding an empty one at the front of its bucket if the key is new.
// 0x00000001403CEE60
void** Map_1403CEE60::sub_00000001403CEE60(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount);
    Node_1403CEE60** ppBucket = &ppBuckets[Hash_1403CEE60(nKeyRef) & (nBucketCount - 1)];
    Node_1403CEE60** ppSlot = ppBucket;
    for (Node_1403CEE60* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1403CEE60* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1403CEE60* pAllocator = (AllocatorRaw_1403CEE60*)sub_0000000140BB4BD0();
        AllocFn_1403CEE60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1403CEE60*)pfnAlloc(pAllocator, sizeof(Node_1403CEE60), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->pValue = nullptr;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400F9220((sub_000000014098D230_Object*)this, nBucketCount * 2);
    }
    return &pNode->pValue;
}
