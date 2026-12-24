struct IAllocator_1412CC7B0;
IAllocator_1412CC7B0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1412CC7B0;
typedef void* (*AllocFn_1412CC7B0)(AllocatorRaw_1412CC7B0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1412CC7B0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1412CC7B0 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1412CC7B0
{
    AllocatorVtbl_1412CC7B0* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

struct Node_1412CC7B0
{
    Node_1412CC7B0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    int nValue;                             // 0x10
};

static inline unsigned long long Hash_1412CC7B0(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1412CC7B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412CC7B0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void** sub_00000001412CC7B0(const unsigned long long& nKeyRef);
};

// Returns the integer slot for the key, adding a zero one at the front of its bucket if the key is new.
// 0x00000001412CC7B0
void** Map_1412CC7B0::sub_00000001412CC7B0(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_1412CC7B0** ppBucket = &ppBuckets[Hash_1412CC7B0(nKeyRef) & (nBucketCount - 1)];
    Node_1412CC7B0** ppSlot = ppBucket;
    for (Node_1412CC7B0* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1412CC7B0* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1412CC7B0* pAllocator = (AllocatorRaw_1412CC7B0*)sub_0000000140B3AC60();
        AllocFn_1412CC7B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1412CC7B0*)pfnAlloc(pAllocator, sizeof(Node_1412CC7B0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
    }
    return (void**)&pNode->nValue;
}
