// blz chained hash set of ints: emplace(key). Returns {iterator, inserted}; a new node goes at the end of its
// chain, and the table doubles when the load factor is exceeded.
struct BlzIntHashNode_140166C20
{
    BlzIntHashNode_140166C20* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_140166C20** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x140BB4BD0
struct VTable
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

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

inline BlzIntHashNode_140166C20** FindLink(BlzIntHashNode_140166C20** link, int key)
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

struct Iterator_140166C20
{
    BlzIntHashNode_140166C20* pNode;            // 0x00
    BlzIntHashNode_140166C20** ppBucket;        // 0x08
    BlzIntHashNode_140166C20** ppEnd;           // 0x10

    Iterator_140166C20(BlzIntHashNode_140166C20* node, BlzIntHashNode_140166C20** bucket, BlzIntHashNode_140166C20** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140166C20
{
    Iterator_140166C20 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140166C20(const Iterator_140166C20& i, bool b) : it(i), bInserted(b) {}
};

struct IntHashSet_140166C20 : BlzIntHashTable
{
    InsertResult_140166C20 Emplace(const int& key);
};

// 0x0000000140166C20
InsertResult_140166C20 IntHashSet_140166C20::Emplace(const int& key)
{
    if (!ppBuckets)
        sub_0000000140097090_Rehash(this, nBucketCount);
    auto bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    auto link = FindLink(bucket, key);
    if (*link)
        return InsertResult_140166C20(Iterator_140166C20(*link, bucket, ppBuckets + nBucketCount), false);

    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
    auto node = static_cast<BlzIntHashNode_140166C20*>(allocate(allocator, sizeof(BlzIntHashNode_140166C20), 16));
    node->pNext = nullptr;
    node->nKey = key;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097090_Rehash(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    }
    return InsertResult_140166C20(Iterator_140166C20(node, bucket, ppBuckets + nBucketCount), true);
}
