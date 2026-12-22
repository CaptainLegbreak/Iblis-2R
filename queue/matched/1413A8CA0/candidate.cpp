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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1413A8CA0;
inline void* AllocateBytes(unsigned long long nSize, unsigned long long nAlign) {
    IAllocator_415AEB00* allocator = sub_0000000140BB4BD0();
    void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)allocator)[1];
    return pfnAllocate(allocator, nSize, nAlign); }

struct Owner_1413A8CA0
{
    Object_1413A8CA0* p;

    explicit Owner_1413A8CA0(Object_1413A8CA0* pObject) : p(pObject) {}
    __forceinline Object_1413A8CA0* Release()
    {
        Object_1413A8CA0* pOld = p;
        p = nullptr;
        return pOld;
    }

    ~Owner_1413A8CA0();   // 0x00000001413A7D40
};

// What a node holds: a key and the object it owns.
struct Pair_1413A8CA0
{
    unsigned int nKey;                          // 0x00
    Owner_1413A8CA0 tValue;                     // 0x08

    Pair_1413A8CA0(const unsigned int& n, Owner_1413A8CA0& t) : nKey(n), tValue(t.Release()) {}
};

struct Node_1413A8CA0
{
    Node_1413A8CA0* pNext;                      // 0x00
    unsigned int nKey;                                   // 0x08
    Owner_1413A8CA0 tValue;                     // 0x10
};

struct UIntHashTable_14008B260;
struct UIntHashTable_140097280
{
    unsigned long long nBucketCount;            // 0x00
    Node_1413A8CA0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140097280(UIntHashTable_14008B260* pTable, unsigned long long nBucketCount);   // 0x0000000140097280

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

inline Node_1413A8CA0** FindLink(Node_1413A8CA0** link, const unsigned int& key)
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

struct Iterator_1413A8CA0
{
    Node_1413A8CA0* pNode;                      // 0x00
    Node_1413A8CA0** ppBucket;                  // 0x08
    Node_1413A8CA0** ppEnd;                     // 0x10

    Iterator_1413A8CA0(Node_1413A8CA0* node, Node_1413A8CA0** bucket, Node_1413A8CA0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_1413A8CA0
{
    Iterator_1413A8CA0 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_1413A8CA0(const Iterator_1413A8CA0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_1413A8CA0 : UIntHashTable_140097280
{
    InsertResult_1413A8CA0 Emplace(const unsigned int& key, Owner_1413A8CA0& value);
};

// 0x00000001413A8CA0
InsertResult_1413A8CA0 IntObjectMap_1413A8CA0::Emplace(const unsigned int& key, Owner_1413A8CA0& value)
{
    if (!ppBuckets)
        sub_0000000140097280(reinterpret_cast<UIntHashTable_14008B260*>(this), nBucketCount);
    Node_1413A8CA0* node = static_cast<Node_1413A8CA0*>(AllocateBytes(sizeof(Node_1413A8CA0), 16));
    node->pNext = nullptr;
    new (&node->nKey) Pair_1413A8CA0(key, value);
    const unsigned int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    auto existing = *link;
    if (existing)
    {
        node->tValue.~Owner_1413A8CA0();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_1413A8CA0(Iterator_1413A8CA0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = existing;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097280(reinterpret_cast<UIntHashTable_14008B260*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_1413A8CA0(Iterator_1413A8CA0(node, bucket, ppBuckets + nBucketCount), true);
}
