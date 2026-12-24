// blz chained hash set of ints: emplace(key). Returns {iterator, inserted}; a new node goes at the end of its
// chain, and the table doubles when the load factor is exceeded.
struct BlzIntHashNode_140138740
{
    BlzIntHashNode_140138740* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_140138740** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x140B3AC60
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

inline BlzIntHashNode_140138740** FindLink(BlzIntHashNode_140138740** link, int key)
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

struct Iterator_140138740
{
    BlzIntHashNode_140138740* pNode;            // 0x00
    BlzIntHashNode_140138740** ppBucket;        // 0x08
    BlzIntHashNode_140138740** ppEnd;           // 0x10

    Iterator_140138740(BlzIntHashNode_140138740* node, BlzIntHashNode_140138740** bucket, BlzIntHashNode_140138740** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140138740
{
    Iterator_140138740 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140138740(const Iterator_140138740& i, bool b) : it(i), bInserted(b) {}
};

struct IntHashSet_140138740 : BlzIntHashTable
{
    InsertResult_140138740 Emplace(const int& key);
};

// 0x0000000140138740
InsertResult_140138740 IntHashSet_140138740::Emplace(const int& key)
{
    if (!ppBuckets)
        sub_0000000140086A40_Rehash(this, nBucketCount);
    auto bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    auto link = FindLink(bucket, key);
    if (*link)
        return InsertResult_140138740(Iterator_140138740(*link, bucket, ppBuckets + nBucketCount), false);

    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
    auto node = static_cast<BlzIntHashNode_140138740*>(allocate(allocator, sizeof(BlzIntHashNode_140138740), 16));
    node->pNext = nullptr;
    node->nKey = key;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140086A40_Rehash(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    }
    return InsertResult_140138740(Iterator_140138740(node, bucket, ppBuckets + nBucketCount), true);
}
