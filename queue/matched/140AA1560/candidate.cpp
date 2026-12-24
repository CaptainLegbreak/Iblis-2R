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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140AA1560
{
    virtual ~Object_140AA1560();
};

struct Owner_140AA1560
{
    Object_140AA1560* p;

    __forceinline Object_140AA1560* Release()
    {
        Object_140AA1560* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_140AA1560()
    {
        if (p)
            delete p;
    }
};

struct Node_140AA1560
{
    Node_140AA1560* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_140AA1560 tValue;                     // 0x10
};

struct UIntHashTable_1409E9040
{
    unsigned long long nBucketCount;            // 0x00
    Node_140AA1560** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_00000001409E9040(UIntHashTable_1409E9040* pMap, unsigned long long nRequested);   // 0x00000001409E9040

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

inline Node_140AA1560** FindLink(Node_140AA1560** link, unsigned int key)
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

struct Iterator_140AA1560
{
    Node_140AA1560* pNode;                      // 0x00
    Node_140AA1560** ppBucket;                  // 0x08
    Node_140AA1560** ppEnd;                     // 0x10

    Iterator_140AA1560(Node_140AA1560* node, Node_140AA1560** bucket, Node_140AA1560** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140AA1560
{
    Iterator_140AA1560 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140AA1560(const Iterator_140AA1560& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140AA1560 : UIntHashTable_1409E9040
{
    InsertResult_140AA1560 Emplace(const unsigned int& key, Owner_140AA1560& value);
};

// 0x0000000140AA1560
InsertResult_140AA1560 IntObjectMap_140AA1560::Emplace(const unsigned int& key, Owner_140AA1560& value)
{
    if (!ppBuckets)
        sub_00000001409E9040(this, nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto node = static_cast<Node_140AA1560*>(allocator->Allocate(sizeof(Node_140AA1560), 16));
    node->pNext = nullptr;
    node->nKey = key;
    node->tValue.p = value.Release();
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_140AA1560();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140AA1560(Iterator_140AA1560(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001409E9040(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140AA1560(Iterator_140AA1560(node, bucket, ppBuckets + nBucketCount), true);
}
