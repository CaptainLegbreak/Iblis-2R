// iblis: std:c++17
// blz chained hash map from a 64-bit id to a value of 0x2D8 bytes: emplace(piecewise_construct, key tuple, value tuple).
// The node is built first; if the key is already there, the new node is destroyed again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_140518DC0
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Value_1404F1590;
void sub_0000000140518670(Value_1404F1590* pValue);   // 0x0000000140518670
struct KeyTuple_140518DC0;
struct ValueTuple_140518DC0;

struct Node_140518DC0
{
    Node_140518DC0* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    char aValue[0x2D8];                         // 0x10

};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140518DC0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220_Rehash(U64HashTable_1400F9220*, unsigned long long);   // 0x1400F9220

inline unsigned long long Hash(const unsigned long long& key)
{
    unsigned long long x = key;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140518DC0** FindLink(Node_140518DC0** link, unsigned long long key)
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

struct Iterator_140518DC0
{
    Node_140518DC0* pNode;                      // 0x00
    Node_140518DC0** ppBucket;                  // 0x08
    Node_140518DC0** ppEnd;                     // 0x10

    Iterator_140518DC0(Node_140518DC0* node, Node_140518DC0** bucket, Node_140518DC0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140518DC0
{
    Iterator_140518DC0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140518DC0(const Iterator_140518DC0& i, bool b) : it(i), bInserted(b) {}
};

struct Node_140518DC0;
struct Tag_140519060 { explicit Tag_140519060() = default; };
inline constexpr Tag_140519060 g_tPiecewise_140519060{};
void sub_0000000140519060(Node_140518DC0* pNode, int nUnused, Tag_140519060 tPiecewise, KeyTuple_140518DC0* pKey, ValueTuple_140518DC0* pValue);   // 0x0000000140519060

struct IdMap_140518DC0 : BlzIntHashTable
{
    InsertResult_140518DC0 Emplace(int nUnused, KeyTuple_140518DC0* pKey, ValueTuple_140518DC0* pValue);
};

// 0x0000000140518DC0
InsertResult_140518DC0 IdMap_140518DC0::Emplace(int nUnused, KeyTuple_140518DC0* pKey, ValueTuple_140518DC0* pValue)
{
    if (!ppBuckets)
        sub_00000001400F9220_Rehash(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_140518DC0**>(allocator))->Allocate;
    auto node = static_cast<Node_140518DC0*>(allocate(allocator, sizeof(Node_140518DC0), 16));
    // the callee reads neither its second nor its third argument and the call sets neither, so what was passed isn't
    // known: 0, and an empty tag for the constructor that takes two tuples
    sub_0000000140519060(node, 0, g_tPiecewise_140519060, pKey, pValue);
    const unsigned long long& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        sub_0000000140518670((Value_1404F1590*)node->aValue);
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140518DC0(Iterator_140518DC0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220_Rehash(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140518DC0(Iterator_140518DC0(node, bucket, ppBuckets + nBucketCount), true);
}
