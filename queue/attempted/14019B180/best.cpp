struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_14019B180;
typedef void* (*AllocFn_14019B180)(Allocator_14019B180* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_14019B180
{
    void* pfnSlot0;                         // 0x00
    AllocFn_14019B180 pfnAlloc;             // 0x08
};
struct Allocator_14019B180
{
    AllocatorVtbl_14019B180* pVtbl;         // 0x00
};
struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_000000014019B3B0(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x000000014019B3B0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_14019B180
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    int nValue;                             // 0x0C
};
struct Map_14019B180 : UIntHashTable_14008B260
{
    int& sub_000000014019B180(const unsigned int& nKey);
};
extern Map_14019B180 g_00000001419EB808;   // 0x00000001419EB808
// iblis: differs this unit's own view of the types; same registers and sizes

struct Emplaced_14019B180
{
    Node_14019B180* pNode;
    bool bInserted;
};

inline Emplaced_14019B180 TryEmplace_14019B180(Map_14019B180* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_000000014019B3B0(pMap, pMap->nBucketCount);
    unsigned int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14008B260** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Emplaced_14019B180 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_14019B180* pAllocator = (Allocator_14019B180*)sub_0000000140BB4BD0();
        AllocFn_14019B180 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_14019B180* pNode = (Node_14019B180*)pfnAlloc(pAllocator, sizeof(Node_14019B180), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_000000014019B3B0(nullptr, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_14019B180*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x000000014019B180
int& Map_14019B180::sub_000000014019B180(const unsigned int& nKeyRef)
{
    return TryEmplace_14019B180(&g_00000001419EB808, nKeyRef).pNode->nValue;
}
