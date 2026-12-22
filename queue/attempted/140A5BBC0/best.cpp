struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
void sub_0000000140A5BD30(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140A5BD30

struct Node_140A5BBC0
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    long long nValue;                       // 0x10
};
struct Map_140A5BBC0 : UIntHashTable_14008B260
{
    long long& sub_0000000140A5BBC0(const unsigned int& nKey);
};

struct Emplaced_140A5BBC0
{
    Node_140A5BBC0* pNode;
    bool bInserted;
};

inline Emplaced_140A5BBC0 TryEmplace_140A5BBC0(Map_140A5BBC0* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_0000000140A5BD30(pMap, pMap->nBucketCount);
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
    Emplaced_140A5BBC0 tResult;
    UIntHashNode_14008B260* pFound = *ppSlot;
    if (!pFound)
    {
        Node_140A5BBC0* pNode = (Node_140A5BBC0*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_140A5BBC0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14008B260*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_0000000140A5BD30(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_140A5BBC0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x0000000140A5BBC0
long long& Map_140A5BBC0::sub_0000000140A5BBC0(const unsigned int& nKeyRef)
{
    return TryEmplace_140A5BBC0(this, nKeyRef).pNode->nValue;
}
