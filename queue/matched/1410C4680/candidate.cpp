struct IAllocator_415AEB00;
struct AllocatorTable_1410C4680
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00
{
    AllocatorTable_1410C4680* pTable;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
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
void sub_000000014007C1C0(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x000000014007C1C0

struct Node_1410C4680
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    long long nValue;                       // 0x10
};
struct Map_1410C4680 : UIntHashTable_14007C1C0
{
};

struct Emplaced_1410C4680
{
    Node_1410C4680* pNode;
    bool bInserted;
};

inline Emplaced_1410C4680 TryEmplace_1410C4680(Map_1410C4680* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_000000014007C1C0(pMap, pMap->nBucketCount);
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
    Emplaced_1410C4680 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        auto pfnAllocate = pAllocator->pTable->Allocate;
        Node_1410C4680* pNode = (Node_1410C4680*)pfnAllocate(pAllocator, sizeof(Node_1410C4680), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_000000014007C1C0(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_1410C4680*)pFound;
    tResult.bInserted = false;
    return tResult;
}

extern Map_1410C4680* g_0000000141E76FA0;   // 0x0000000141E76FA0

// Returns the value the global map holds for the key, adding a zero at the front of its bucket when the key is new (and
// doubling the buckets when the map gets too full).
// 0x00000001410C4680
long long* sub_00000001410C4680(void* pUnused, const unsigned int* pKey)
{
    return &TryEmplace_1410C4680(g_0000000141E76FA0, *pKey).pNode->nValue;
}
