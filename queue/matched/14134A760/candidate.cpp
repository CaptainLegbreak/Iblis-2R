// blz chained hash map from a 64-bit id to an object: emplace(key, value). The node is built first; if the key is already there, it is freed
// again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_14134A760
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_14134A760;

struct Node_14134A760
{
    Node_14134A760* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Object_14134A760* pValue;                    // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_14134A760** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220*, unsigned long long);   // 0x1400F9220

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

inline Node_14134A760** FindLink(Node_14134A760** link, unsigned long long key)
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

struct Iterator_14134A760
{
    Node_14134A760* pNode;                      // 0x00
    Node_14134A760** ppBucket;                  // 0x08
    Node_14134A760** ppEnd;                     // 0x10

    Iterator_14134A760(Node_14134A760* node, Node_14134A760** bucket, Node_14134A760** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_14134A760
{
    Iterator_14134A760 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_14134A760(const Iterator_14134A760& i, bool b) : it(i), bInserted(b) {}
};

struct IdObjectMap_14134A760 : BlzIntHashTable
{
    InsertResult_14134A760 Emplace(const unsigned long long& key, Object_14134A760* const& value);
};

// 0x000000014134A760
InsertResult_14134A760 IdObjectMap_14134A760::Emplace(const unsigned long long& key, Object_14134A760* const& value)
{
    if (!ppBuckets)
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_14134A760**>(allocator))->Allocate;
    auto node = static_cast<Node_14134A760*>(allocate(allocator, sizeof(Node_14134A760), 16));
    node->pNext = nullptr;
    node->nKey = key;
    node->pValue = value;
    const unsigned long long& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_14134A760(Iterator_14134A760(existing, bucket, ppBuckets + nBucketCount), false);
    }

    // non-original: volatile keeps this second store, which the original has.
    *(Node_14134A760* volatile*)&node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14134A760(Iterator_14134A760(node, bucket, ppBuckets + nBucketCount), true);
}
