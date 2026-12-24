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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_140C33B80
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Node_140C33B80
{
    Node_140C33B80* pNext;                      // 0x00
    int nKey;                                   // 0x08
    void* value;                                  // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140C33B80** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40

bool sub_0000000140087690(BlzIntHashTable* pMap);   // 0x0000000140087690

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

inline Node_140C33B80** FindLink(Node_140C33B80** link, int key)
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

struct Iterator_140C33B80
{
    Node_140C33B80* pNode;                      // 0x00
    Node_140C33B80** ppBucket;                  // 0x08
    Node_140C33B80** ppEnd;                     // 0x10

    Iterator_140C33B80(Node_140C33B80* node, Node_140C33B80** bucket, Node_140C33B80** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140C33B80
{
    Iterator_140C33B80 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140C33B80(const Iterator_140C33B80& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140C33B80 : BlzIntHashTable
{
    InsertResult_140C33B80 Emplace(const int& key, void* const& value);
};

// 0x0000000140C33B80
InsertResult_140C33B80 IntObjectMap_140C33B80::Emplace(const int& key, void* const& value)
{
    if (!ppBuckets)
        sub_0000000140086A40_Rehash(this, nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_140C33B80**>(allocator))->Allocate;
    auto node = static_cast<Node_140C33B80*>(allocate(allocator, sizeof(Node_140C33B80), 16));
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
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140C33B80(Iterator_140C33B80(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if (sub_0000000140087690(this))
    {
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140C33B80(Iterator_140C33B80(node, bucket, ppBuckets + nBucketCount), true);
}
