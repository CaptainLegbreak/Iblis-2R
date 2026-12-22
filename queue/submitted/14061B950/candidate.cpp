#include <cstring>
// The unsigned-keyed hash map's operator[] for 64-byte values: finds the key's node, or adds one with a zeroed value
// at the head of its bucket (doubling the buckets when the map gets too full), and returns the value's address.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410ECA30;
typedef void* (*AllocFn_1410ECA30)(Allocator_1410ECA30* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorVtbl_1410ECA30
{
    void* pfnSlot0;                         // 0x00
    AllocFn_1410ECA30 pfnAlloc;             // 0x08
};
struct Allocator_1410ECA30
{
    AllocatorVtbl_1410ECA30* pVtbl;         // 0x00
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

struct Value64_14061B950
{
    unsigned long long a[8];
};
struct Node_14061B950 : UIntHashNode_14008B260
{
    Value64_14061B950 tValue;               // +0x10
};

static inline unsigned long long Hash_1410ECA30(unsigned int nKey)
{
    unsigned long long nHash = nKey;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct Map_14061B950 : UIntHashTable_14008B260
{
    Value64_14061B950* sub_000000014061B950(const unsigned int& nKey);
};

// 0x000000014061B950
Value64_14061B950* Map_14061B950::sub_000000014061B950(const unsigned int& nKey)
{
    if (!ppBuckets)
        sub_0000000140097280(this, nBucketCount);
    UIntHashNode_14008B260** ppBucket = &ppBuckets[Hash_1410ECA30(nKey) & (nBucketCount - 1)];
    UIntHashNode_14008B260** ppSlot = ppBucket;
    for (UIntHashNode_14008B260* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    Node_14061B950* pNode = (Node_14061B950*)*ppSlot;
    if (!pNode)
    {
        Allocator_1410ECA30* pAllocator = (Allocator_1410ECA30*)sub_0000000140BB4BD0();
        AllocFn_1410ECA30 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pNode = (Node_14061B950*)pfnAlloc(pAllocator, sizeof(Node_14061B950), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        memset(&pNode->tValue, 0, sizeof(pNode->tValue));
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140097280(this, nBucketCount * 2);
    }
    return &pNode->tValue;
}
