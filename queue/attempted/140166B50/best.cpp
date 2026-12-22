// Adds an owned object to the owner's int-keyed map unless the key is taken; the map's emplace takes the object
// over, and whatever it did not take is deleted.
struct Object_140166E00
{
    virtual ~Object_140166E00();
};

struct Owner_140166E00
{
    Object_140166E00* p;

    __forceinline Object_140166E00* Release()
    {
        Object_140166E00* pOld = p;
        p = nullptr;
        return pOld;
    }

    __forceinline ~Owner_140166E00()
    {
        if (p)
            delete p;
    }
};

struct Node_140166E00
{
    Node_140166E00* pNext;                      // 0x00
    int nKey;                                   // 0x08
    Owner_140166E00 tValue;                     // 0x10
};

struct BlzIntHashTable
{
    unsigned long long nBucketCount;            // 0x00
    Node_140166E00** ppBuckets;                 // 0x08
    unsigned long long nSize;                   // 0x10
    float fMaxLoadFactor;                       // 0x18
};
void sub_0000000140097090_Rehash(BlzIntHashTable*, unsigned long long);   // 0x140097090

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

inline Node_140166E00** FindLink(Node_140166E00** link, int key)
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

struct Iterator_140166E00
{
    Node_140166E00* pNode;                      // 0x00
    Node_140166E00** ppBucket;                  // 0x08
    Node_140166E00** ppEnd;                     // 0x10

    Iterator_140166E00(Node_140166E00* node, Node_140166E00** bucket, Node_140166E00** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }
};

struct InsertResult_140166E00
{
    Iterator_140166E00 it;                      // 0x00
    bool bInserted;                             // 0x18

    InsertResult_140166E00(const Iterator_140166E00& i, bool b) : it(i), bInserted(b) {}
};

struct IntObjectMap_140166E00 : BlzIntHashTable
{
    InsertResult_140166E00 Emplace(const int& key, Owner_140166E00& value);   // 0x0000000140166E00
};

struct Owner_140166B50
{
    void* pVtbl;                        // 0x00
    IntObjectMap_140166E00 tMap;        // 0x08

    void Add(Object_140166E00* pObject, int nKey);
};

// 0x0000000140166B50
void Owner_140166B50::Add(Object_140166E00* pObject, int nKey)
{
    if (Node_140166E00** ppBuckets = tMap.ppBuckets)
    {
        Node_140166E00** ppLink = FindLink(&ppBuckets[Hash(nKey) & (tMap.nBucketCount - 1)], nKey);
        if (*ppLink)
            return;
    }
    Owner_140166E00 tOwned;
    tOwned.p = pObject;
    tMap.Emplace(nKey, tOwned);
}
