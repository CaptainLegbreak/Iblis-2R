struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140650E60;
typedef void* (*AllocFn_140650E60)(Allocator_140650E60* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140650E60
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140650E60 pfnAlloc;             // 0x08
};
struct Allocator_140650E60
{
    AllocatorVtbl_140650E60* pVtbl;         // 0x00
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
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

struct Node_140650E60
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    int nValue;                             // 0x0C
};
struct Map_140650E60 : UIntHashTable_14008B260
{
    int& sub_0000000140650E60(const unsigned int& nKey);
};

struct Emplaced_140650E60
{
    Node_140650E60* pNode;
    bool bInserted;
};

inline Emplaced_140650E60 TryEmplace_140650E60(Map_140650E60* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140097280(pMap, pMap->nBucketCount);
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
    Emplaced_140650E60 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_140650E60* pAllocator = (Allocator_140650E60*)sub_0000000140BB4BD0();
        AllocFn_140650E60 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_140650E60* pNode = (Node_140650E60*)pfnAlloc(pAllocator, sizeof(Node_140650E60), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_0000000140097280(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_140650E60*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x0000000140650E60
int& Map_140650E60::sub_0000000140650E60(const unsigned int& nKeyRef)
{
    return TryEmplace_140650E60(this, nKeyRef).pNode->nValue;
}
