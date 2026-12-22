// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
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

struct AllocatorTable_140D1EEB0
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
struct Allocator_140D1EEB0
{
    const AllocatorTable_140D1EEB0* pTable;
};
struct Owner_140D1EEB0;
void sub_0000000140088280(Owner_140D1EEB0* pThis, Owner_140D1EEB0* pOther);   // 0x0000000140088280
void sub_000000014005CC30(Owner_140D1EEB0* pThis);   // 0x000000014005CC30

// A list that can be taken over.
struct Owner_140D1EEB0
{
    void* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10

    __forceinline Owner_140D1EEB0(Owner_140D1EEB0&& tOther) : pData(nullptr), nSize(0), nCapacity(0) { sub_0000000140088280(this, &tOther); }
    __forceinline ~Owner_140D1EEB0() { sub_000000014005CC30(this); }
};

struct Node_140D1EEB0
{
    Node_140D1EEB0* pNext;                      // 0x00
    unsigned char nKey;                                  // 0x08
    Node_140D1EEB0(const unsigned char& key, Owner_140D1EEB0&& value) : pNext(nullptr), nKey(key), tValue(static_cast<Owner_140D1EEB0&&>(value)) {}
    Owner_140D1EEB0 tValue;                     // 0x10
};

struct UIntHashTable_140097460
{
    unsigned long long nBucketCount;            // 0x00
    Node_140D1EEB0** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x28
};
void sub_0000000140097460(UIntHashTable_140097460* pMap, unsigned long long nRequested);   // 0x0000000140097460

inline unsigned long long Hash(const unsigned char& key) { const unsigned int k = key; unsigned long long x = k; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL; x ^= x >> 33; return x; } 
inline Node_140D1EEB0** FindLink(Node_140D1EEB0** link, unsigned char key)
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

struct Iterator_140D1EEB0
{
    Node_140D1EEB0* pNode;                      // 0x00
    Node_140D1EEB0** ppBucket;                  // 0x08
    Node_140D1EEB0** ppEnd;                     // 0x10

    Iterator_140D1EEB0(Node_140D1EEB0* node, Node_140D1EEB0** bucket, Node_140D1EEB0** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140D1EEB0
{
    Iterator_140D1EEB0 it;                      // 0x00
    bool bInserted;                             // 0x28

    InsertResult_140D1EEB0(const Iterator_140D1EEB0& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140D1EEB0 : UIntHashTable_140097460
{
    InsertResult_140D1EEB0 Emplace(const unsigned char& key, Owner_140D1EEB0& value);
};

// 0x0000000140D1EEB0
InsertResult_140D1EEB0 IntObjectMap_140D1EEB0::Emplace(const unsigned char& key, Owner_140D1EEB0& value)
{
    if (!ppBuckets)
        sub_0000000140097460(this, nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto pfnAllocate = reinterpret_cast<Allocator_140D1EEB0*>(allocator)->pTable->pfnAllocate;
    auto node = new (pfnAllocate(allocator, sizeof(Node_140D1EEB0), 16)) Node_140D1EEB0(key, static_cast<Owner_140D1EEB0&&>(value));
    const unsigned char nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_140D1EEB0();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140D1EEB0(Iterator_140D1EEB0(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = *link; *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140097460(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140D1EEB0(Iterator_140D1EEB0(node, bucket, ppBuckets + nBucketCount), true);
}
