// The map's insert is in this file because the original deletes with a jump, which the compiler only does once it sees that the insert
// doesn't keep the address of the value it is handed.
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct VTable_140138920
{
    void* unused;
    void* (*Allocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
};

struct Object_140138920
{
    virtual ~Object_140138920();
};

struct Owner_140138920
{
    Object_140138920* p;

    __forceinline Object_140138920* Release()
    {
        Object_140138920* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_140138920()
    {
        if (p)
            delete p;
    }
};

struct Node_140138920
{
    Node_140138920* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Owner_140138920 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140138920** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140086A40_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140086A40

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

inline Node_140138920** FindLink(Node_140138920** link, int key)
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

struct Iterator_140138920
{
    Node_140138920* pNode;                      // 0x00
    Node_140138920** ppBucket;                  // 0x08
    Node_140138920** ppEnd;                     // 0x10

    Iterator_140138920(Node_140138920* node, Node_140138920** bucket, Node_140138920** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140138920
{
    Iterator_140138920 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140138920(const Iterator_140138920& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140138920 : BlzIntHashTable
{
    __forceinline bool Contains(const int& key) const
    {
        if (!ppBuckets)
            return false;
        return *FindLink(&ppBuckets[Hash(key) & (nBucketCount - 1)], key) != nullptr;
    }
    InsertResult_140138920 Emplace(const int& key, Owner_140138920& value);
};

// 0x0000000140138920
__declspec(noinline) InsertResult_140138920 IntObjectMap_140138920::Emplace(const int& key, Owner_140138920& value)
{
    if (!ppBuckets)
        sub_0000000140086A40_Rehash(this, nBucketCount);
    auto allocator = sub_0000000140B3AC60();
    auto allocate = (*reinterpret_cast<VTable_140138920**>(allocator))->Allocate;
    auto node = static_cast<Node_140138920*>(allocate(allocator, sizeof(Node_140138920), 16));
    node->pNext = nullptr;
    node->nKey = key;
    node->tValue.p = value.Release();
    const int& nodeKey = node->nKey;
    auto bucket = &ppBuckets[Hash(nodeKey) & (nBucketCount - 1)];
    auto link = FindLink(bucket, nodeKey);
    if (auto existing = *link)
    {
        node->tValue.~Owner_140138920();
        sub_0000000140B3AC60()->Free(node);
        return InsertResult_140138920(Iterator_140138920(existing, bucket, ppBuckets + nBucketCount), false);
    }

    node->pNext = nullptr;
    *link = node;
    ++nSize;
    if ((float)nSize / (float)nBucketCount > fMaxLoadFactor)
    {
        sub_0000000140086A40_Rehash(this, nBucketCount * 2);
        bucket = &ppBuckets[Hash(node->nKey) & (nBucketCount - 1)];
    }
    return InsertResult_140138920(Iterator_140138920(node, bucket, ppBuckets + nBucketCount), true);
}

struct Owner_1401A1E50
{
    const void* pVtbl;                  // 0x00
    IntObjectMap_140138920 tMap;        // 0x08

    void Add(Object_140138920* pObject, int nKey);
};

// Adds the object under the key unless the key is taken. What the map did not take is deleted.
// 0x00000001401A1E50
void Owner_1401A1E50::Add(Object_140138920* pObject, int nKey)
{
    const int tKey = nKey;
    if (tMap.Contains(tKey))
        return;
    Owner_140138920 tOwned;
    tOwned.p = pObject;
    tMap.Emplace(tKey, tOwned);
}
