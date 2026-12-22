#include <new>
// blz chained hash map from a 64-bit id to a shared pointer and two words: emplace(key, value). The node is built first; if the key is already there, it is freed
// again. Returns {iterator, inserted}.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct VTable_140C27230
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

extern "C" long _InterlockedDecrement(long volatile*);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140C27230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};

static inline void Release(RefCount_140C27230* pRef)
{
    if (pRef && _InterlockedDecrement(&pRef->nUses) == 0)
    {
        pRef->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRef->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRef->DeleteThis();
    }
}

struct SharedPtr_140C27230
{
    void* pObject;                              // 0x00
    RefCount_140C27230* pRef;                   // 0x08

    __forceinline SharedPtr_140C27230(SharedPtr_140C27230&& other) : pObject(other.pObject), pRef(other.pRef)
    {
        other.pObject = nullptr;
        other.pRef = nullptr;
    }
    __forceinline ~SharedPtr_140C27230() { Release(pRef); }
};

// What the map holds: a shared pointer and two words.
struct Value_140C27230
{
    SharedPtr_140C27230 ptr;                    // 0x00
    unsigned long long a;                       // 0x10
    unsigned long long b;                       // 0x18

    __forceinline Value_140C27230(Value_140C27230&& other) : ptr(static_cast<SharedPtr_140C27230&&>(other.ptr)), a(other.a), b(other.b)
    {
    }
};

struct Node_140C27230
{
    Node_140C27230* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    Value_140C27230 value;                      // 0x10

    __forceinline Node_140C27230(const unsigned long long& key, Value_140C27230&& v)
        : pNext(nullptr), nKey(key), value(static_cast<Value_140C27230&&>(v))
    {
    }
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140C27230** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
struct U64HashTable_1400F9220;
void sub_00000001400F9220(U64HashTable_1400F9220*, unsigned long long);   // 0x1400F9220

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

inline Node_140C27230** FindLink(Node_140C27230** link, unsigned long long key)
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

struct Iterator_140C27230
{
    Node_140C27230* pNode;                      // 0x00
    Node_140C27230** ppBucket;                  // 0x08
    Node_140C27230** ppEnd;                     // 0x10

    Iterator_140C27230(Node_140C27230* node, Node_140C27230** bucket, Node_140C27230** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140C27230
{
    Iterator_140C27230 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140C27230(const Iterator_140C27230& i, bool b) : it(i), bInserted(b) {}
};

struct IdObjectMap_140C27230 : BlzIntHashTable
{
    InsertResult_140C27230 Emplace(const unsigned long long& key, Value_140C27230&& value);
};

// 0x0000000140C27230
InsertResult_140C27230 IdObjectMap_140C27230::Emplace(const unsigned long long& key, Value_140C27230&& value)
{
    if (!ppBuckets)
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount);
    auto allocator = sub_0000000140BB4BD0();
    auto allocate = (*reinterpret_cast<VTable_140C27230**>(allocator))->Allocate;
    auto node = new (allocate(allocator, sizeof(Node_140C27230), 16)) Node_140C27230(key, static_cast<Value_140C27230&&>(value));
    const unsigned long long& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->~Node_140C27230();
        sub_0000000140BB4BD0()->Free(node);
        return InsertResult_140C27230(Iterator_140C27230(existing, bucket, ppBuckets + nBucketCount), false);
    }

    // non-original: volatile keeps this second store, which the original has.
    *(Node_140C27230* volatile*)&node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_00000001400F9220(reinterpret_cast<U64HashTable_1400F9220*>(this), nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140C27230(Iterator_140C27230(node, bucket, ppBuckets + nBucketCount), true);
}
