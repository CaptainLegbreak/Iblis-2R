struct IAllocator_415AEB00;
struct AllocatorTable_141148CC0
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct IAllocator_415AEB00
{
    AllocatorTable_141148CC0* pTable;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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
void sub_000000014008B260(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x000000014008B260

struct Node_141148CC0
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    long long nValue;                       // 0x10
};
struct Map_141148CC0 : UIntHashTable_14008B260
{
};

struct Emplaced_141148CC0
{
    Node_141148CC0* pNode;
    bool bInserted;
};

inline Emplaced_141148CC0 TryEmplace_141148CC0(Map_141148CC0* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_000000014008B260(pMap, pMap->nBucketCount);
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
    Emplaced_141148CC0 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = pAllocator->pTable->Allocate;
        Node_141148CC0* pNode = (Node_141148CC0*)pfnAllocate(pAllocator, sizeof(Node_141148CC0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_000000014008B260(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_141148CC0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

extern Map_141148CC0* g_0000000141F66210;   // 0x0000000141F66210

// Returns the value the global map holds for the key, adding a zero at the front of its bucket when the key is new (and
// doubling the buckets when the map gets too full).
// 0x0000000141148CC0
long long* sub_0000000141148CC0(void* pUnused, const unsigned int* pKey)
{
    return &TryEmplace_141148CC0(g_0000000141F66210, *pKey).pNode->nValue;
}
