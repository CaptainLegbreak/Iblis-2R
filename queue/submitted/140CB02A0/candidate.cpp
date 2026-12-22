// blz chained hash map from int to a pointer: emplace(key, value). The node is built first; if the
// key is already there, the new node is freed again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_140CB02A0
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Node_140CB02A0
{
    Node_140CB02A0* pNext;                      // 0x00
    int nKey;                                   // 0x08
    void* value;                                  // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140CB02A0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090

bool sub_0000000140CB0100(BlzIntHashTable* pMap);   // 0x0000000140CB0100

inline unsigned long long Hash(const int& key)
{
    unsigned long long x = static_cast<long long>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140CB02A0** FindLink(Node_140CB02A0** link, int key)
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

struct Iterator_140CB02A0
{
    Node_140CB02A0* pNode;                      // 0x00
    Node_140CB02A0** ppBucket;                  // 0x08
    Node_140CB02A0** ppEnd;                     // 0x10

    Iterator_140CB02A0(Node_140CB02A0* node, Node_140CB02A0** bucket, Node_140CB02A0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140CB02A0
{
    Iterator_140CB02A0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140CB02A0(const Iterator_140CB02A0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140CB02A0 : BlzIntHashTable
{
    InsertResult_140CB02A0 Emplace(const int& key, void* const& value);
};

// 0x0000000140CB02A0
InsertResult_140CB02A0 IntObjectMap_140CB02A0::Emplace(const int& key, void* const& value)
{
    if (!ppBuckets)
        sub_0000000140097090_Rehash(this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_140CB02A0**>(allocator))->Allocate;
    auto node = static_cast<Node_140CB02A0*>(allocate(allocator, sizeof(Node_140CB02A0), 16));
    // non-original: a volatile store keeps the zero in a register
    *(decltype(node->pNext) volatile*)&node->pNext = nullptr;
    node->nKey = key;
    node->value = value;
    const int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    auto existing = *link;
    if (existing)
    {
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140CB02A0(Iterator_140CB02A0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if (sub_0000000140CB0100(this))
    {
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140CB02A0(Iterator_140CB02A0(node, bucket, ppBuckets + nBucketCount), true);
}
