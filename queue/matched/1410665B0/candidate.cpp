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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_1410665B0
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_1410662E0;
void sub_00000001410662E0(Object_1410662E0** ppMessage);   // 0x00000001410662E0

struct Owner_1410665B0
{
    Object_1410662E0* p;

    explicit Owner_1410665B0(Object_1410662E0* pObject) : p(pObject) {}
    __forceinline Object_1410662E0* Release()
    {
        Object_1410662E0* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_1410665B0()
    {
        sub_00000001410662E0(&p);
    }
};

// What a node holds: a key and the object it owns.
struct Pair_1410665B0
{
    unsigned int nKey;                          // 0x00
    Owner_1410665B0 tValue;                     // 0x08

    Pair_1410665B0(const unsigned int& n, Owner_1410665B0& t) : nKey(n), tValue(t.Release()) {}
};

struct Node_1410665B0
{
    Node_1410665B0* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_1410665B0 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_1410665B0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct UIntHashTable_14007C1C0;
void sub_0000000140086C30(UIntHashTable_14007C1C0* pTable, unsigned long long nBucketCount);   // 0x0000000140086C30

inline unsigned long long Hash(const unsigned int& key)
{
    unsigned long long x = key;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1410665B0** FindLink(Node_1410665B0** link, unsigned int key)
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

struct Iterator_1410665B0
{
    Node_1410665B0* pNode;                      // 0x00
    Node_1410665B0** ppBucket;                  // 0x08
    Node_1410665B0** ppEnd;                     // 0x10

    Iterator_1410665B0(Node_1410665B0* node, Node_1410665B0** bucket, Node_1410665B0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_1410665B0
{
    Iterator_1410665B0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_1410665B0(const Iterator_1410665B0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_1410665B0 : BlzIntHashTable
{
    InsertResult_1410665B0 Emplace(const unsigned int& key, Owner_1410665B0& value);
};

// 0x00000001410665B0
InsertResult_1410665B0 IntObjectMap_1410665B0::Emplace(const unsigned int& key, Owner_1410665B0& value)
{
    if (!ppBuckets)
        sub_0000000140086C30((UIntHashTable_14007C1C0*)this, nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_1410665B0**>(allocator))->Allocate;
    auto node = static_cast<Node_1410665B0*>(allocate(allocator, sizeof(Node_1410665B0), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_1410665B0(key, value);
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_1410665B0();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_1410665B0(Iterator_1410665B0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140086C30((UIntHashTable_14007C1C0*)this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1410665B0(Iterator_1410665B0(node, bucket, ppBuckets + nBucketCount), true);
}
