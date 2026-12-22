// blz chained hash map from unsigned int to an owned object: emplace(key, std::move(value)). The node is built first; if the
// key is already there, the new node and the object it took are destroyed again. Returns {iterator, inserted}.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_1410EA880
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_1410EA5B0;
void sub_00000001410EA5B0(Object_1410EA5B0** ppMessage);   // 0x00000001410EA5B0

struct Owner_1410EA880
{
    Object_1410EA5B0* p;

    explicit Owner_1410EA880(Object_1410EA5B0* pObject) : p(pObject) {}
    __forceinline Object_1410EA5B0* Release()
    {
        Object_1410EA5B0* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_1410EA880()
    {
        sub_00000001410EA5B0(&p);
    }
};

// What a node holds: a key and the object it owns.
struct Pair_1410EA880
{
    unsigned int nKey;                          // 0x00
    Owner_1410EA880 tValue;                     // 0x08

    Pair_1410EA880(const unsigned int& n, Owner_1410EA880& t) : nKey(n), tValue(t.Release()) {}
};

struct Node_1410EA880
{
    Node_1410EA880* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_1410EA880 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_1410EA880** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct UIntHashTable_14008B260;
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

inline unsigned long long Hash(const unsigned int& key)
{
    unsigned long long x = key;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1410EA880** FindLink(Node_1410EA880** link, unsigned int key)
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

struct Iterator_1410EA880
{
    Node_1410EA880* pNode;                      // 0x00
    Node_1410EA880** ppBucket;                  // 0x08
    Node_1410EA880** ppEnd;                     // 0x10

    Iterator_1410EA880(Node_1410EA880* node, Node_1410EA880** bucket, Node_1410EA880** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_1410EA880
{
    Iterator_1410EA880 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_1410EA880(const Iterator_1410EA880& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_1410EA880 : BlzIntHashTable
{
    InsertResult_1410EA880 Emplace(const unsigned int& key, Owner_1410EA880& value);
};

// 0x00000001410EA880
InsertResult_1410EA880 IntObjectMap_1410EA880::Emplace(const unsigned int& key, Owner_1410EA880& value)
{
    if (!ppBuckets)
        sub_0000000140097280((UIntHashTable_14008B260*)this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_1410EA880**>(allocator))->Allocate;
    auto node = static_cast<Node_1410EA880*>(allocate(allocator, sizeof(Node_1410EA880), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_1410EA880(key, value);
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_1410EA880();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_1410EA880(Iterator_1410EA880(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097280((UIntHashTable_14008B260*)this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410EA880(Iterator_1410EA880(node, bucket, ppBuckets + nBucketCount), true);
}
