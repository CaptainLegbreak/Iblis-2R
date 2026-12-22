// blz chained hash map from int to an owned object: emplace(key, std::move(value)). The node is built first; if the
// key is already there, the new node and the object it took are destroyed again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_140166E00
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_140166E00
{
    virtual ~Object_140166E00();
};

struct Owner_140166E00
{
    Object_140166E00* p;

    __forceinline Object_140166E00* Release()
    {
        Object_140166E00* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_140166E00()
    {
        if (p)
            delete p;
    }
};

struct Node_140166E00
{
    Node_140166E00* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Owner_140166E00 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140166E00** ppBuckets;                 // 0x08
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

inline Node_140166E00** FindLink(Node_140166E00** link, int key)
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

struct Iterator_140166E00
{
    Node_140166E00* pNode;                      // 0x00
    Node_140166E00** ppBucket;                  // 0x08
    Node_140166E00** ppEnd;                     // 0x10

    Iterator_140166E00(Node_140166E00* node, Node_140166E00** bucket, Node_140166E00** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140166E00
{
    Iterator_140166E00 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140166E00(const Iterator_140166E00& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140166E00 : BlzIntHashTable
{
    InsertResult_140166E00 Emplace(const int& key, Owner_140166E00& value);
};

// 0x0000000140166E00
InsertResult_140166E00 IntObjectMap_140166E00::Emplace(const int& key, Owner_140166E00& value)
{
    if (!ppBuckets)
        sub_0000000140097090_Rehash(this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_140166E00**>(allocator))->Allocate;
    auto node = static_cast<Node_140166E00*>(allocate(allocator, sizeof(Node_140166E00), 16));
    node->pNext = nullptr;
    node->nKey = key;
    node->tValue.p = value.Release();
    const int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_140166E00();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140166E00(Iterator_140166E00(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097090_Rehash(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140166E00(Iterator_140166E00(node, bucket, ppBuckets + nBucketCount), true);
}
