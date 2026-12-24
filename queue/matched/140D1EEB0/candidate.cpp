// blz chained hash map from a byte to an array: emplace(key, std::move(value)). The node is built first; if the
// key is already there, the new node and the array it took are destroyed again. Returns {iterator, inserted}.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_140D1EEB0
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

// The allocator's own free, called on the array's buffer.
struct Item_140C6DB20;
struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
struct Array_140C6DB20
{
    Item_140C6DB20* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Array_140C6DB20(Array_140C6DB20& tOther) : pData(nullptr), nSize(0), nCapacity(0) { Move(&tOther); }
    void Move(Array_140C6DB20* pOther);   // 0x0000000140088280
    __forceinline ~Array_140C6DB20() { sub_000000014005CC30((DynArray*)this); }
};
// What a node holds: a key and its array.
struct Pair_140D1EEB0
{
    unsigned char nKey;                          // 0x00
    Array_140C6DB20 tValue;                     // 0x08

    Pair_140D1EEB0(const unsigned char& n, Array_140C6DB20& t) : nKey(n), tValue(t) {}
};

struct Node_140D1EEB0
{
    Node_140D1EEB0* pNext;                      // 0x00
    unsigned char nKey;                                   // 0x08
    Array_140C6DB20 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140D1EEB0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct ByteHashTable_97460;
void sub_0000000140097460_Rehash(ByteHashTable_97460* pTable, unsigned long long nBucketCount);   // 0x0000000140097460

inline unsigned long long Hash(const unsigned char& key)
{
    unsigned long long x = key;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140D1EEB0** FindLink(Node_140D1EEB0** link, unsigned char key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Iterator_140D1EEB0
{
    Node_140D1EEB0* pNode;                      // 0x00
    Node_140D1EEB0** ppBucket;                  // 0x08
    Node_140D1EEB0** ppEnd;                     // 0x10

    Iterator_140D1EEB0(Node_140D1EEB0* node, Node_140D1EEB0** bucket, Node_140D1EEB0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140D1EEB0
{
    Iterator_140D1EEB0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140D1EEB0(const Iterator_140D1EEB0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140D1EEB0 : BlzIntHashTable
{
    InsertResult_140D1EEB0 Emplace(const unsigned char& key, Array_140C6DB20& value);
};

// 0x0000000140D1EEB0
InsertResult_140D1EEB0 IntObjectMap_140D1EEB0::Emplace(const unsigned char& key, Array_140C6DB20& value)
{
    if (!ppBuckets)
        sub_0000000140097460_Rehash((ByteHashTable_97460*)this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_140D1EEB0**>(allocator))->Allocate;
    auto node = static_cast<Node_140D1EEB0*>(allocate(allocator, sizeof(Node_140D1EEB0), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_140D1EEB0(key, value);
    const unsigned char& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Array_140C6DB20();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140D1EEB0(Iterator_140D1EEB0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097460_Rehash((ByteHashTable_97460*)this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140D1EEB0(Iterator_140D1EEB0(node, bucket, ppBuckets + nBucketCount), true);
}
