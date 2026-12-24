// blz chained hash map from a 64-bit id to an object: emplace(key, value). The node is built first; if the key is already there, it is freed
// again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_1400DD120
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_1400DD120;
#include <new>

// Owns its object.
struct Owned_1400DD120
{
    Object_1400DD120* p;

    explicit Owned_1400DD120(Object_1400DD120* pObject) : p(pObject) {}
    Object_1400DD120* Release()
    {
        Object_1400DD120* pOld = p;
        p = nullptr;
        return pOld;
    }
    ~Owned_1400DD120();   // 0x00000001400DCC00
};

struct Pair_1400DD120
{
    unsigned long long nKey;
    Owned_1400DD120 tValue;
    Pair_1400DD120(const unsigned long long& n, Owned_1400DD120&& t) : nKey(n), tValue(t.Release()) {}
};

struct Node_1400DD120
{
    Node_1400DD120* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Owned_1400DD120 tValue;                      // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_1400DD120** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct U64HashTable_1400DD330;
void sub_00000001400DD330(U64HashTable_1400DD330*, unsigned long long);   // 0x1400DD330

inline unsigned long long Hash(const unsigned long long& key)
{
    unsigned long long x = key;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1400DD120** FindLink(Node_1400DD120** link, unsigned long long key)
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

struct Iterator_1400DD120
{
    Node_1400DD120* pNode;                      // 0x00
    Node_1400DD120** ppBucket;                  // 0x08
    Node_1400DD120** ppEnd;                     // 0x10

    Iterator_1400DD120(Node_1400DD120* node, Node_1400DD120** bucket, Node_1400DD120** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_1400DD120
{
    Iterator_1400DD120 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_1400DD120(const Iterator_1400DD120& i, bool b) : it(i), bInserted(b) {}
};

struct IdObjectMap_1400DD120 : BlzIntHashTable
{
    InsertResult_1400DD120 Emplace(const unsigned long long& key, Owned_1400DD120&& value);
};

// 0x00000001400DD120
InsertResult_1400DD120 IdObjectMap_1400DD120::Emplace(const unsigned long long& key, Owned_1400DD120&& value)
{
    if (!ppBuckets)
        sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_1400DD120**>(allocator))->Allocate;
    auto node = static_cast<Node_1400DD120*>(allocate(allocator, sizeof(Node_1400DD120), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_1400DD120(key, static_cast<Owned_1400DD120&&>(value));
    const unsigned long long& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    auto existing = *link;
    if (existing)
    {
        node->tValue.~Owned_1400DD120();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_1400DD120(Iterator_1400DD120(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400DD330(reinterpret_cast<U64HashTable_1400DD330*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1400DD120(Iterator_1400DD120(node, bucket, ppBuckets + nBucketCount), true);
}
