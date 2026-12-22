// iblis: std:c++17
// The unsigned-keyed hash map's operator[] for 40-byte slot values: finds the key's node, or adds one holding an empty slot
// at the head of its bucket (doubling the buckets when the map gets too full), and returns the value's address.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_1410ECA30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// A type-erased callable; 1 alone is an empty one.
struct Value40_140923500
{
    unsigned long long nValue;
    unsigned long long a[4];

    Value40_140923500& operator=(Value40_140923500&& tOther);   // 0x000000014008B000
    // iblis: differs it moves a callable (see queue/attempted/14008B000); the other unit names it as a string of the same size
};
struct Node_140923500 : UIntHashNode_14008B260
{
    Value40_140923500 tValue;               // +0x10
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

struct Map_140923500 : UIntHashTable_14008B260
{
    __forceinline Value40_140923500& operator[](const unsigned int& nKey);
    void sub_0000000140923500(unsigned int nKey, Value40_140923500* pValue);
};

__forceinline Value40_140923500& Map_140923500::operator[](const unsigned int& nKey)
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
    Node_140923500* pNode = (Node_140923500*)*ppSlot;
    if (!pNode)
    {
        Allocator_1410ECA30* pAllocator = (Allocator_1410ECA30*)sub_0000000140BB4BD0();
        pNode = (Node_140923500*)pAllocator->Allocate(sizeof(Node_140923500), 0x10);
        pNode->pNext = *ppBucket;
        pNode->nKey = nKey;
        pNode->tValue.a[0] = 0;
        pNode->tValue.a[1] = 0;
        pNode->tValue.a[2] = 0;
        pNode->tValue.a[3] = 0;
        pNode->tValue.nValue = 1;
        *ppBucket = pNode;
        ++nSize;
        if (static_cast<float>(nSize) / static_cast<float>(nBucketCount) > fMaxLoadFactor)
            sub_0000000140097280(this, nBucketCount * 2);
    }
    return pNode->tValue;
}

// Stores a value under a key.
// 0x0000000140923500
void Map_140923500::sub_0000000140923500(unsigned int nKey, Value40_140923500* pValue)
{
    (*this)[nKey] = static_cast<Value40_140923500&&>(*pValue);
}
