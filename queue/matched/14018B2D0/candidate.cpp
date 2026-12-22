// blz chained hash map from int to int: emplace(key, value). The node is built first; if the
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
struct VTable_14018B2D0
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Node_14018B2D0
{
    Node_14018B2D0* pNext;                      // 0x00
    int nKey;                                   // 0x08
    int value;                                  // 0x0C
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_14018B2D0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090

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

inline Node_14018B2D0** FindLink(Node_14018B2D0** link, int key)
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

struct Iterator_14018B2D0
{
    Node_14018B2D0* pNode;                      // 0x00
    Node_14018B2D0** ppBucket;                  // 0x08
    Node_14018B2D0** ppEnd;                     // 0x10

    Iterator_14018B2D0(Node_14018B2D0* node, Node_14018B2D0** bucket, Node_14018B2D0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_14018B2D0
{
    Iterator_14018B2D0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_14018B2D0(const Iterator_14018B2D0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_14018B2D0 : BlzIntHashTable
{
    InsertResult_14018B2D0 Emplace(const int& key, int const& value);
};

// 0x000000014018B2D0
InsertResult_14018B2D0 IntObjectMap_14018B2D0::Emplace(const int& key, int const& value)
{
    if (!ppBuckets)
        sub_0000000140097090_Rehash(this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_14018B2D0**>(allocator))->Allocate;
    auto node = static_cast<Node_14018B2D0*>(allocate(allocator, sizeof(Node_14018B2D0), 16));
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
        return InsertResult_14018B2D0(Iterator_14018B2D0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097090_Rehash(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_14018B2D0(Iterator_14018B2D0(node, bucket, ppBuckets + nBucketCount), true);
}
