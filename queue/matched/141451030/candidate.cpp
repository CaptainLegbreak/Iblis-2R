struct IAllocator_141451030;
IAllocator_141451030* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_141451030;
typedef void* (*AllocFn_141451030)(AllocatorRaw_141451030* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141451030
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141451030 pfnAlloc;             // 0x08
};
struct AllocatorRaw_141451030
{
    AllocatorVtbl_141451030* pVtbl;         // 0x00
};

struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330* pObject, unsigned long long nValue);   // 0x00000001400DD330

struct Value_141451030
{
    unsigned long long nTagged;             // 0x00  1: empty
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Node_141451030
{
    Node_141451030* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_141451030 tValue;                  // 0x10
};

static inline unsigned long long Hash_141451030(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_141451030
{
    unsigned long long nBucketCount;        // 0x00
    Node_141451030** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Value_141451030* sub_0000000141451030(const unsigned long long& nKeyRef);
};

// Returns the 0x28-byte value for the key, adding an empty one at the front of its bucket if the key is new.
// 0x0000000141451030
Value_141451030* Map_141451030::sub_0000000141451030(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount);
    Node_141451030** ppBucket = &ppBuckets[Hash_141451030(nKeyRef) & (nBucketCount - 1)];
    Node_141451030** ppSlot = ppBucket;
    for (Node_141451030* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_141451030* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_141451030* pAllocator = (AllocatorRaw_141451030*)sub_0000000140B3AC60();
        AllocFn_141451030 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_141451030*)pfnAlloc(pAllocator, sizeof(Node_141451030), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->tValue.p08 = nullptr;
        pNode->tValue.p10 = nullptr;
        pNode->tValue.p18 = nullptr;
        pNode->tValue.p20 = nullptr;
        pNode->tValue.nTagged = 1;
        *ppBucket = pNode;
        ++nSize;
        if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
            sub_00000001400DD330((U64HashTable_1400DD330*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
