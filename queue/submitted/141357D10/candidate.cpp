struct IAllocator_141357D10;
IAllocator_141357D10* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141357D10;
typedef void* (*AllocFn_141357D10)(AllocatorRaw_141357D10* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141357D10
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141357D10 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141357D10
{
    AllocatorVtbl_141357D10* pVtbl;         // 0x00
};

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Node_141357D10
{
    Node_141357D10* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nValue;                             // 0x10
};

static inline unsigned long long Hash_141357D10(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_141357D10
{
    unsigned long long nBucketCount;        // 0x00
    Node_141357D10** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void** sub_0000000141357D10(const unsigned long long& nKeyRef);
};

// Returns the integer slot for the key, adding a zero one at the front of its bucket if the key is new.
// 0x0000000141357D10
void** Map_141357D10::sub_0000000141357D10(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount);
    Node_141357D10** ppBucket = &ppBuckets[Hash_141357D10(nKeyRef) & (nBucketCount - 1)];
    Node_141357D10** ppSlot = ppBucket;
    for (Node_141357D10* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_141357D10* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_141357D10* pAllocator = (AllocatorRaw_141357D10*)sub_0000000140BB4BD0();
        AllocFn_141357D10 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_141357D10*)pfnAlloc(pAllocator, sizeof(Node_141357D10), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount * 2);
    }
    return (void**)&pNode->nValue;
}
