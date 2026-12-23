struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140842A40;
typedef void* (*AllocFn_140842A40)(Allocator_140842A40* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_140842A40
{
    void* pfnSlot0;                         // 0x00
    AllocFn_140842A40 pfnAlloc;             // 0x08
};
struct Allocator_140842A40
{
    AllocatorVtbl_140842A40* pVtbl;         // 0x00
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
void sub_0000000140843860(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140843860
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_140842A40
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    void* pValue;                           // 0x10
};
struct Map_140842A40 : UIntHashTable_14008B260
{
    void*& sub_0000000140842A40(const unsigned int& nKey);
};
extern Map_140842A40 g_0000000141D0B5A0;   // 0x0000000141D0B5A0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Emplaced_140842A40
{
    Node_140842A40* pNode;
    bool bInserted;
};

inline Emplaced_140842A40 TryEmplace_140842A40(Map_140842A40* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140843860(pMap, pMap->nBucketCount);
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
    Emplaced_140842A40 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_140842A40* pAllocator = (Allocator_140842A40*)sub_0000000140BB4BD0();
        AllocFn_140842A40 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_140842A40* pNode = (Node_140842A40*)pfnAlloc(pAllocator, sizeof(Node_140842A40), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->pValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        const unsigned long long nBuckets = pMap->nBucketCount;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(nBuckets) > pMap->fMaxLoadFactor)
            sub_0000000140843860(nullptr, nBuckets * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_140842A40*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x0000000140842A40
void*& Map_140842A40::sub_0000000140842A40(const unsigned int& nKeyRef)
{
    return TryEmplace_140842A40(&g_0000000141D0B5A0, nKeyRef).pNode->pValue;
}
