struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_14009C860;
typedef void* (*AllocFn_14009C860)(Allocator_14009C860* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14009C860
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14009C860 pfnAlloc;             // 0x08
};
struct Allocator_14009C860
{
    AllocatorVtbl_14009C860* pVtbl;         // 0x00
};
struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    int nKey;                                       // +0x08
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_000000014009C9E0(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x000000014009C9E0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_14009C860
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    int nKey;                               // 0x08
    int nValue;                             // 0x0C
};
struct HashTable_14009C180 : UIntHashTable_14007C1C0
{
    int& sub_000000014009C860(const int& nKey);
};
extern HashTable_14009C180 g_00000001418E5C50;   // 0x00000001418E5C50

struct Emplaced_14009C860
{
    Node_14009C860* pNode;
    bool bInserted;
};

inline Emplaced_14009C860 TryEmplace_14009C860(HashTable_14009C180* pMap, const int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_000000014009C9E0(pMap, pMap->nBucketCount);
    int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14007C1C0** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == (int)pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Emplaced_14009C860 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_14009C860* pAllocator = (Allocator_14009C860*)sub_0000000140B3AC60();
        AllocFn_14009C860 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_14009C860* pNode = (Node_14009C860*)pfnAlloc(pAllocator, sizeof(Node_14009C860), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_000000014009C9E0(nullptr, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_14009C860*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x000000014009C860
int& HashTable_14009C180::sub_000000014009C860(const int& nKeyRef)
{
    return TryEmplace_14009C860(&g_00000001418E5C50, nKeyRef).pNode->nValue;
}
