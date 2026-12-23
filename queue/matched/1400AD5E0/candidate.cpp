struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1400AD5E0;
typedef void* (*AllocFn_1400AD5E0)(Allocator_1400AD5E0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1400AD5E0
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1400AD5E0 pfnAlloc;             // 0x08
};
struct Allocator_1400AD5E0
{
    AllocatorVtbl_1400AD5E0* pVtbl;         // 0x00
};
struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    int nKey;                                       // +0x08
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_00000001400AD760(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x00000001400AD760
// iblis: differs this unit's own view of the types; same registers and sizes

struct Node_1400AD5E0
{
    UIntHashNode_14008B260* pNext;          // 0x00
    int nKey;                               // 0x08
    int nValue;                             // 0x0C
};
struct HashTable_1400ACF00 : UIntHashTable_14008B260
{
    int& sub_00000001400AD5E0(const int& nKey);
};
extern HashTable_1400ACF00 g_00000001419D4C30;   // 0x00000001419D4C30
// iblis: differs this unit's own view of the types; same registers and sizes

struct Emplaced_1400AD5E0
{
    Node_1400AD5E0* pNode;
    bool bInserted;
};

inline Emplaced_1400AD5E0 TryEmplace_1400AD5E0(HashTable_1400ACF00* pMap, const int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_00000001400AD760(pMap, pMap->nBucketCount);
    int nKey = nKeyRef;
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    UIntHashNode_14008B260** ppBucket = &pMap->ppBuckets[nHash & (pMap->nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == (int)pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Emplaced_1400AD5E0 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Allocator_1400AD5E0* pAllocator = (Allocator_1400AD5E0*)sub_0000000140BB4BD0();
        AllocFn_1400AD5E0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        Node_1400AD5E0* pNode = (Node_1400AD5E0*)pfnAlloc(pAllocator, sizeof(Node_1400AD5E0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_00000001400AD760(nullptr, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_1400AD5E0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x00000001400AD5E0
int& HashTable_1400ACF00::sub_00000001400AD5E0(const int& nKeyRef)
{
    return TryEmplace_1400AD5E0(&g_00000001419D4C30, nKeyRef).pNode->nValue;
}
