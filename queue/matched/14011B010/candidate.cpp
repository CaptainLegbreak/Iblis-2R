// blz chained hash set of ints: emplace(key). Returns {iterator, inserted}; a new node goes at the end of its
// chain, and the table grows through 0x140087690, which says whether it rehashed.
struct BlzIntHashNode_14011B010
{
    BlzIntHashNode_14011B010* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_14011B010** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_14054D2D0 declaration is same prefix viewed by grow helper.
bool sub_0000000140087690(BlzIntHashTable*);   // 0x140087690
// iblis: differs Same table prefix as canonical Hash_14054D2D0 view; actual rehash template uses BlzIntHashTable.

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

inline BlzIntHashNode_14011B010** FindLink(BlzIntHashNode_14011B010** link, int key)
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

struct Iterator_14011B010
{
    BlzIntHashNode_14011B010* pNode;            // 0x00
    BlzIntHashNode_14011B010** ppBucket;        // 0x08
    BlzIntHashNode_14011B010** ppEnd;           // 0x10

    Iterator_14011B010(BlzIntHashNode_14011B010* node, BlzIntHashNode_14011B010** bucket, BlzIntHashNode_14011B010** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_14011B010
{
    Iterator_14011B010 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_14011B010(const Iterator_14011B010& i, bool b) : it(i), bInserted(b) {}
};

struct IntHashSet_14011B010 : BlzIntHashTable
{
    InsertResult_14011B010 Emplace(const int& key);
};

// 0x000000014011B010
InsertResult_14011B010 IntHashSet_14011B010::Emplace(const int& key)
{
    if (!ppBuckets)
        sub_0000000140086A40_Rehash(this, nBucketCount);
    auto bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    auto link = FindLink(bucket, key);
    if (*link)
        return InsertResult_14011B010(Iterator_14011B010(*link, bucket, ppBuckets + nBucketCount), false);

    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
    auto node = static_cast<BlzIntHashNode_14011B010*>(allocate(allocator, sizeof(BlzIntHashNode_14011B010), 16));
    node->pNext = nullptr;
    node->nKey = key;
    *link = node;
    ++nSize;
    if (sub_0000000140087690(this))
        bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    return InsertResult_14011B010(Iterator_14011B010(node, bucket, ppBuckets + nBucketCount), true);
}
