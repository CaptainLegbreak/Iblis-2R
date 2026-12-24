struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_14015FEA0;
typedef void* (*AllocFn_14015FEA0)(Allocator_14015FEA0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14015FEA0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14015FEA0 pfnAlloc;             // 0x08
};
struct Allocator_14015FEA0
{
    AllocatorVtbl_14015FEA0* pVtbl;         // 0x00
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
void sub_00000001401600D0(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x00000001401600D0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_14015FEA0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    int nValue;                             // 0x0C
};
struct Map_14015FEA0 : UIntHashTable_14007C1C0
{
    int& sub_000000014015FEA0(const unsigned int& nKey);
};
extern Map_14015FEA0 g_00000001418FC798;   // 0x00000001418FC798
// iblis: differs this unit's own view of the types; same registers and sizes

struct Emplaced_14015FEA0
{
    Node_14015FEA0* pNode;
    bool bInserted;
};

inline Emplaced_14015FEA0 TryEmplace_14015FEA0(Map_14015FEA0* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_00000001401600D0(pMap, pMap->nBucketCount);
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
    Emplaced_14015FEA0 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_14015FEA0* pAllocator = (Allocator_14015FEA0*)sub_0000000140B3AC60();
        AllocFn_14015FEA0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_14015FEA0* pNode = (Node_14015FEA0*)pfnAlloc(pAllocator, sizeof(Node_14015FEA0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_00000001401600D0(nullptr, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_14015FEA0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x000000014015FEA0
int& Map_14015FEA0::sub_000000014015FEA0(const unsigned int& nKeyRef)
{
    return TryEmplace_14015FEA0(&g_00000001418FC798, nKeyRef).pNode->nValue;
}
