#include <cstring>
// The unsigned-keyed hash map's operator[] for 64-byte values: finds the key's node, or adds one with a zeroed value
// at the head of its bucket (doubling the buckets when the map gets too full), and returns the value's address.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_141068750;
typedef void* (*AllocFn_141068750)(Allocator_141068750* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_141068750
{
    void* pfnSlot0;                         // 0x00
    AllocFn_141068750 pfnAlloc;             // 0x08
};
struct Allocator_141068750
{
    AllocatorVtbl_141068750* pVtbl;         // 0x00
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
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

struct Value64_1405AC170
{
    unsigned long long a[8];
};
struct Node_1405AC170 : UIntHashNode_14007C1C0
{
    Value64_1405AC170 tValue;               // +0x10
};

static inline unsigned long long Hash_141068750(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_1405AC170 : UIntHashTable_14007C1C0
{
    Value64_1405AC170* sub_00000001405AC170(const unsigned int& nKey);
};

// 0x00000001405AC170
Value64_1405AC170* Map_1405AC170::sub_00000001405AC170(const unsigned int& nKey)
{
    if (!ppBuckets)
        sub_0000000140086C30(this, nBucketCount);
    UIntHashNode_14007C1C0** ppBucket = &ppBuckets[Hash_141068750(nKey) & (nBucketCount - 1)];
    UIntHashNode_14007C1C0** ppSlot = ppBucket;
    for (UIntHashNode_14007C1C0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_1405AC170* pNode = (Node_1405AC170*)*ppSlot;
    if (!pNode)
    {
        Allocator_141068750* pAllocator = (Allocator_141068750*)sub_0000000140B3AC60();
        AllocFn_141068750 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_1405AC170*)pfnAlloc(pAllocator, sizeof(Node_1405AC170), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        memset(&pNode->tValue, 0, sizeof(pNode->tValue));
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140086C30(this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
