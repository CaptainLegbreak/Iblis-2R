struct IAllocator_1414DF660;
IAllocator_1414DF660* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs allocator object typed by its vtable layout
struct AllocatorRaw_1414DF660;
typedef void* (*AllocFn_1414DF660)(AllocatorRaw_1414DF660* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1414DF660
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1414DF660 pfnAlloc;             // 0x08
};
struct AllocatorRaw_1414DF660
{
    AllocatorVtbl_1414DF660* pVtbl;         // 0x00
};

struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220* pObject, unsigned long long nValue);   // 0x00000001400F9220

struct Value_1414DF660
{
    unsigned long long nTagged;             // 0x00  1: empty
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Node_1414DF660
{
    Node_1414DF660* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_1414DF660 tValue;                  // 0x10
};

static inline unsigned long long Hash_1414DF660(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1414DF660
{
    unsigned long long nBucketCount;        // 0x00
    Node_1414DF660** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    Value_1414DF660* sub_00000001414DF660(const unsigned long long& nKeyRef);
};

// Returns the 0x28-byte value for the key, adding an empty one at the front of its bucket if the key is new.
// 0x00000001414DF660
Value_1414DF660* Map_1414DF660::sub_00000001414DF660(const unsigned long long& nKeyRef)
{
    if (!ppBuckets)
        sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount);
    Node_1414DF660** ppBucket = &ppBuckets[Hash_1414DF660(nKeyRef) & (nBucketCount - 1)];
    Node_1414DF660** ppSlot = ppBucket;
    for (Node_1414DF660* pCur = *ppSlot; pCur; pCur = *ppSlot)
    {
        if (nKeyRef == pCur->nKey)
            break;
        ppSlot = &pCur->pNext;
    }
    Node_1414DF660* pNode = *ppSlot;
    if (!pNode)
    {
        AllocatorRaw_1414DF660* pAllocator = (AllocatorRaw_1414DF660*)sub_0000000140BB4BD0();
        AllocFn_1414DF660 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1414DF660*)pfnAlloc(pAllocator, sizeof(Node_1414DF660), 0x10);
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
            sub_00000001400F9220((U64HashTable_1400F9220*)this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
