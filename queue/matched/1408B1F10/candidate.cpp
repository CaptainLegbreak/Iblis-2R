// iblis: std:c++17
// The unsigned-keyed hash map's operator[] for 40-byte slot values: finds the key's node, or adds one holding an empty slot
// at the head of its bucket (doubling the buckets when the map gets too full), and returns the value's address.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_141068750
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// A type-erased callable; 1 alone is an empty one.
struct Value40_1408B1F10
{
    unsigned long long nValue;
    unsigned long long a[4];

    Value40_1408B1F10& operator=(Value40_1408B1F10&& tOther);   // 0x000000014007BF60
    // iblis: differs it moves a callable (see queue/attempted/14007BF60); the other unit names it as a string of the same size
};
struct Node_1408B1F10 : UIntHashNode_14007C1C0
{
    Value40_1408B1F10 tValue;               // +0x10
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

struct Map_1408B1F10 : UIntHashTable_14007C1C0
{
    __forceinline Value40_1408B1F10& operator[](const unsigned int& nKey);
    void sub_00000001408B1F10(unsigned int nKey, Value40_1408B1F10* pValue);
};

__forceinline Value40_1408B1F10& Map_1408B1F10::operator[](const unsigned int& nKey)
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
    Node_1408B1F10* pNode = (Node_1408B1F10*)*ppSlot;
    if (!pNode)
    {
        Allocator_141068750* pAllocator = (Allocator_141068750*)sub_0000000140B3AC60();
        pNode = (Node_1408B1F10*)pAllocator->Allocate(sizeof(Node_1408B1F10), 0x10);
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
            sub_0000000140086C30(this, nBucketCount * 2);
    }
    return pNode->tValue;
}

// Stores a value under a key.
// 0x00000001408B1F10
void Map_1408B1F10::sub_00000001408B1F10(unsigned int nKey, Value40_1408B1F10* pValue)
{
    (*this)[nKey] = static_cast<Value40_1408B1F10&&>(*pValue);
}
