#include <new>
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

struct Object_141319F60;
inline void* AllocateBytes(unsigned long long nSize, unsigned long long nAlign) {
    IAllocator_415AEB00* allocator = sub_0000000140B3AC60();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)allocator)[1];
    return pfnAllocate(allocator, nSize, nAlign); }

struct Owner_141319F60
{
    Object_141319F60* p;

    explicit Owner_141319F60(Object_141319F60* pObject) : p(pObject) {}
    __forceinline Object_141319F60* Release()
    {
        Object_141319F60* pOld = p;
        p = nullptr;
        return pOld;
    }

    ~Owner_141319F60();   // 0x0000000141319000
};

// What a node holds: a key and the object it owns.
struct Pair_141319F60
{
    unsigned int nKey;                          // 0x00
    Owner_141319F60 tValue;                     // 0x08

    Pair_141319F60(const unsigned int& n, Owner_141319F60& t) : nKey(n), tValue(t.Release()) {}
};

struct Node_141319F60
{
    Node_141319F60* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_141319F60 tValue;                     // 0x10
};

struct UIntHashTable_14007C1C0;
struct UIntHashTable_140086C30
{
    unsigned long long nBucketCount;            // 0x00
    Node_141319F60** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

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

inline Node_141319F60** FindLink(Node_141319F60** link, const unsigned int& key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    } return link;
}

struct Iterator_141319F60
{
    Node_141319F60* pNode;                      // 0x00
    Node_141319F60** ppBucket;                  // 0x08
    Node_141319F60** ppEnd;                     // 0x10

    Iterator_141319F60(Node_141319F60* node, Node_141319F60** bucket, Node_141319F60** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_141319F60
{
    Iterator_141319F60 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_141319F60(const Iterator_141319F60& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_141319F60 : UIntHashTable_140086C30
{
    InsertResult_141319F60 Emplace(const unsigned int& key, Owner_141319F60& value);
};

// 0x0000000141319F60
InsertResult_141319F60 IntObjectMap_141319F60::Emplace(const unsigned int& key, Owner_141319F60& value)
{
    if (!ppBuckets)
        sub_0000000140086C30(reinterpret_cast<UIntHashTable_14007C1C0*>(this), nBucketCount);
    Node_141319F60* node = static_cast<Node_141319F60*>(AllocateBytes(sizeof(Node_141319F60), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_141319F60(key, value);
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    auto existing = *link;
    if (existing)
    {
        node->tValue.~Owner_141319F60();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_141319F60(Iterator_141319F60(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140086C30(reinterpret_cast<UIntHashTable_14007C1C0*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_141319F60(Iterator_141319F60(node, bucket, ppBuckets + nBucketCount), true);
}
