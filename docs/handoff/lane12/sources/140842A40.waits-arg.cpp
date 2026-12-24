struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1407D18D0;
typedef void* (*AllocFn_1407D18D0)(Allocator_1407D18D0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1407D18D0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1407D18D0 pfnAlloc;             // 0x08
};
struct Allocator_1407D18D0
{
    AllocatorVtbl_1407D18D0* pVtbl;         // 0x00
};
struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_1407D26F0(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x00000001407D26F0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_1407D18D0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    void* pValue;                           // 0x10
};
struct Map_1407D18D0 : UIntHashTable_14007C1C0
{
    void*& sub_00000001407D18D0(const unsigned int& nKey);
};
extern Map_1407D18D0 g_0000000141C1C3D0;   // 0x0000000141C1C3D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Emplaced_1407D18D0
{
    Node_1407D18D0* pNode;
    bool bInserted;
};

inline Emplaced_1407D18D0 TryEmplace_1407D18D0(Map_1407D18D0* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_1407D26F0(pMap, pMap->nBucketCount);
    unsigned int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14007C1C0** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Emplaced_1407D18D0 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_1407D18D0* pAllocator = (Allocator_1407D18D0*)sub_0000000140B3AC60();
        AllocFn_1407D18D0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_1407D18D0* pNode = (Node_1407D18D0*)pfnAlloc(pAllocator, sizeof(Node_1407D18D0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->pValue = nullptr;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        const unsigned long long nBuckets = pMap->nBucketCount;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(nBuckets) > pMap->fMaxLoadFactor)
            sub_1407D26F0(nullptr, nBuckets * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_1407D18D0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a null at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x00000001407D18D0
void*& Map_1407D18D0::sub_00000001407D18D0(const unsigned int& nKeyRef)
{
    return TryEmplace_1407D18D0(&g_0000000141C1C3D0, nKeyRef).pNode->pValue;
}
