// blz chained hash set of ints: emplace(key). Returns {iterator, inserted}; a new node goes at the end of its
// chain, and the table grows through 0x140097CE0, which says whether it rehashed.
struct BlzIntHashNode_140140430
{
    BlzIntHashNode_140140430* pNext;            // +0x00
    int nKey;                                   // +0x08
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // +0x00
    BlzIntHashNode_140140430** ppBuckets;       // +0x08
    unsigned long long nSize;                   // +0x10
    float fMaxLoadFactor;                       // +0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090
// iblis: differs Actual independently EQUAL97090 rehash definition uses BlzIntHashTable; older Hash_1405BBDA0 declaration is same prefix viewed by grow helper.
bool sub_0000000140097CE0(BlzIntHashTable*);   // 0x140097CE0
// iblis: differs Same table prefix as canonical Hash_1405BBDA0 view; actual rehash template uses BlzIntHashTable.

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

inline BlzIntHashNode_140140430** FindLink(BlzIntHashNode_140140430** link, int key)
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

struct Iterator_140140430
{
    BlzIntHashNode_140140430* pNode;            // 0x00
    BlzIntHashNode_140140430** ppBucket;        // 0x08
    BlzIntHashNode_140140430** ppEnd;           // 0x10

    Iterator_140140430(BlzIntHashNode_140140430* node, BlzIntHashNode_140140430** bucket, BlzIntHashNode_140140430** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140140430
{
    Iterator_140140430 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140140430(const Iterator_140140430& i, bool b) : it(i), bInserted(b) {}
};

struct IntHashSet_140140430 : BlzIntHashTable
{
    InsertResult_140140430 Emplace(const int& key);
};

// 0x0000000140140430
InsertResult_140140430 IntHashSet_140140430::Emplace(const int& key)
{
    if (!ppBuckets)
        sub_0000000140097090_Rehash(this, nBucketCount);
    auto bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    auto link = FindLink(bucket, key);
    if (*link)
        return InsertResult_140140430(Iterator_140140430(*link, bucket, ppBuckets + nBucketCount), false);

    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable**>(allocator))->Allocate;
    auto node = static_cast<BlzIntHashNode_140140430*>(allocate(allocator, sizeof(BlzIntHashNode_140140430), 16));
    node->pNext = nullptr;
    node->nKey = key;
    *link = node;
    ++nSize;
    if (sub_0000000140097CE0(this))
        bucket = &ppBuckets[Hash(key) & (nBucketCount - 1)];
    return InsertResult_140140430(Iterator_140140430(node, bucket, ppBuckets + nBucketCount), true);
}
