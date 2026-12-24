struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct UIntHashTable_1409E9040
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_00000001409E9040(UIntHashTable_1409E9040* pTable, unsigned long long nBucketCount);   // 0x00000001409E9040

struct Node_1409E8ED0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    long long nValue;                       // 0x10
};
struct Map_1409E8ED0 : UIntHashTable_1409E9040
{
    long long& sub_00000001409E8ED0(const unsigned int& nKey);
};

struct Emplaced_1409E8ED0
{
    Node_1409E8ED0* pNode;
    bool bInserted;
};

inline Emplaced_1409E8ED0 TryEmplace_1409E8ED0(Map_1409E8ED0* pMap, const unsigned int& nKeyRef)
{
    if (!pMap->ppBuckets)
        sub_00000001409E9040(pMap, pMap->nBucketCount);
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
    Emplaced_1409E8ED0 tResult;
    UIntHashNode_14007C1C0* pFound = *ppSlot;
    if (!pFound)
    {
        Node_1409E8ED0* pNode = (Node_1409E8ED0*)sub_0000000140B3AC60()->Allocate(sizeof(Node_1409E8ED0), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKeyRef;
        pNode->nValue = 0;
        *ppBucket = (UIntHashNode_14007C1C0*)pNode;
        ++pMap->nSize;
        if (static_cast<float>(pMap->nSize) / static_cast<float>(pMap->nBucketCount) > pMap->fMaxLoadFactor)
            sub_00000001409E9040(pMap, pMap->nBucketCount * 2);
        tResult.pNode = pNode;
        tResult.bInserted = true;
        return tResult;
    }
    tResult.pNode = (Node_1409E8ED0*)pFound;
    tResult.bInserted = false;
    return tResult;
}

// Returns the value for the key, adding a zero at the front of its bucket when the key is new (and doubling the
// buckets when the map gets too full).
// 0x00000001409E8ED0
long long& Map_1409E8ED0::sub_00000001409E8ED0(const unsigned int& nKeyRef)
{
    return TryEmplace_1409E8ED0(this, nKeyRef).pNode->nValue;
}
