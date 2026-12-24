// Adds an owned object to the owner's int-keyed map unless the key is taken; the map's emplace takes the object
// over, and whatever it did not take is deleted.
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
    InsertResult_140138920 Emplace(const int& key, Owner_140138920& value);   // 0x0000000140138920
};

struct Owner_140138670
{
    void* pVtbl;                        // 0x00
    IntObjectMap_140138920 tMap;        // 0x08

    void Add(Object_140138920* pObject, int nKey);
};

// 0x0000000140138670
void Owner_140138670::Add(Object_140138920* pObject, int nKey)
{
    if (Node_140138920** ppBuckets = tMap.ppBuckets)
    {
        Node_140138920** ppLink = FindLink(&ppBuckets[Hash(nKey) & (tMap.nBucketCount - 1)], nKey);
        if (*ppLink)
            return;
    }
    Owner_140138920 tOwned;
    tOwned.p = pObject;
    tMap.Emplace(nKey, tOwned);
}
