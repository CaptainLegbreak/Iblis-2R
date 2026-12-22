// blz chained hash map from unsigned int to an owned object: emplace(key, std::move(value)). The node is built first; if the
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

struct Object_140B1B430
{
    virtual ~Object_140B1B430();
};

struct Owner_140B1B430
{
    Object_140B1B430* p;

    __forceinline Object_140B1B430* Release()
    {
        Object_140B1B430* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_140B1B430()
    {
        if (p)
            delete p;
    }
};

struct Node_140B1B430
{
    Node_140B1B430* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_140B1B430 tValue;                     // 0x10
};

struct UIntHashTable_140A5BD30
{
    unsigned long long nBucketCount;            // 0x00
    Node_140B1B430** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140A5BD30(UIntHashTable_140A5BD30* pMap, unsigned long long nRequested);   // 0x0000000140A5BD30

inline unsigned long long Hash(const unsigned int& key)
{
    unsigned long long x = key;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_140B1B430** FindLink(Node_140B1B430** link, unsigned int key)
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

struct Iterator_140B1B430
{
    Node_140B1B430* pNode;                      // 0x00
    Node_140B1B430** ppBucket;                  // 0x08
    Node_140B1B430** ppEnd;                     // 0x10

    Iterator_140B1B430(Node_140B1B430* node, Node_140B1B430** bucket, Node_140B1B430** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140B1B430
{
    Iterator_140B1B430 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140B1B430(const Iterator_140B1B430& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140B1B430 : UIntHashTable_140A5BD30
{
    InsertResult_140B1B430 Emplace(const unsigned int& key, Owner_140B1B430& value);
};

// 0x0000000140B1B430
InsertResult_140B1B430 IntObjectMap_140B1B430::Emplace(const unsigned int& key, Owner_140B1B430& value)
{
    if (!ppBuckets)
        sub_0000000140A5BD30(this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto node = static_cast<Node_140B1B430*>(allocator->Allocate(sizeof(Node_140B1B430), 16));
    node->pNext = nullptr;
    node->nKey = key;
    node->tValue.p = value.Release();
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_140B1B430();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140B1B430(Iterator_140B1B430(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140A5BD30(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140B1B430(Iterator_140B1B430(node, bucket, ppBuckets + nBucketCount), true);
}
