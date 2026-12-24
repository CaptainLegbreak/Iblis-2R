struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1405E1590;
typedef void* (*AllocFn_1405E1590)(Allocator_1405E1590* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1405E1590
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1405E1590 pfnAlloc;             // 0x08
};
struct Allocator_1405E1590
{
    AllocatorVtbl_1405E1590* pVtbl;         // 0x00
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
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

struct Node_1405E1590
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    int nValue;                             // 0x0C
};
struct Map_1405E1590 : UIntHashTable_14007C1C0
{
    int& sub_00000001405E1590(const unsigned int& nKey);
};

struct Emplaced_1405E1590
{
    Node_1405E1590* pNode;
    bool bInserted;
};

inline Emplaced_1405E1590 TryEmplace_1405E1590(Map_1405E1590* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140086C30(pMap, pMap->nBucketCount);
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
    Emplaced_1405E1590 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_1405E1590* pAllocator = (Allocator_1405E1590*)sub_0000000140B3AC60();
        AllocFn_1405E1590 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_1405E1590* pNode = (Node_1405E1590*)pfnAlloc(pAllocator, sizeof(Node_1405E1590), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_0000000140086C30(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_1405E1590*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x00000001405E1590
int& Map_1405E1590::sub_00000001405E1590(const unsigned int& nKeyRef)
{
    return TryEmplace_1405E1590(this, nKeyRef).pNode->nValue;
}
