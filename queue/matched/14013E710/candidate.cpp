// iblis: std:c++17
// Whether a map of maps holds a second key under a first one: byte to a table of ints.
struct IntNode_14013E710
{
    IntNode_14013E710* pNext;               // 0x00
    unsigned int nKey;                      // 0x08
};
struct IntTable_14013E710
{
    unsigned long long nBucketCount;        // 0x00
    IntNode_14013E710** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
struct ByteNode_14013E710
{
    ByteNode_14013E710* pNext;              // 0x00
    unsigned char nKey;                     // 0x08
    IntTable_14013E710 tValue;              // 0x10
};
struct BlzHashTable
{
    unsigned long long nBucketCount;        // 0x00
    ByteNode_14013E710** ppBuckets;         // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18
};
extern BlzHashTable g_00000001418FAFA8;   // 0x00000001418FAFA8

static __forceinline unsigned long long HashKey(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
template <class Node, class Key> inline Node** FindLink(Node** ppLink, const Key& nKey)
{
    Node* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}
template <class Node> struct Iterator_14013E710
{
    Node* pNode;                            // 0x00
    Node** ppBucket;                        // 0x08
    Node** ppEnd;                           // 0x10

    Iterator_14013E710(Node* p, Node** b, Node** e) : pNode(p), ppBucket(b), ppEnd(e) {}
    bool operator==(const Iterator_14013E710& t) const { return pNode == t.pNode; }
    bool operator!=(const Iterator_14013E710& t) const { return pNode != t.pNode; }
};
template <class Node> inline Iterator_14013E710<Node> MakeIt(Node** e) { return Iterator_14013E710<Node>(nullptr, e, e); }
template <class Table> inline auto End(const Table& t) { auto e = t.ppBuckets + t.nBucketCount; return MakeIt(e); }
template <class Table, class Key> inline auto Find(const Table& t, const Key& nKey)
{
    auto tEnd = End(t);
    if (!t.ppBuckets)
        return tEnd;
    auto ppBucket = &t.ppBuckets[HashKey(nKey) & (t.nBucketCount - 1)];
    auto it = tEnd; it.pNode = *FindLink(ppBucket, nKey); it.ppBucket = ppBucket; return it;
}
template <class Table, class Key> inline unsigned long long Count(const Table& t, const Key& nKey)
{
    unsigned long long n = 0;
    if (t.ppBuckets)
        for (auto p = t.ppBuckets[HashKey(nKey) & (t.nBucketCount - 1)]; p; p = p->pNext)
            if (nKey == p->nKey)
            {
                n = 1;
                break;
            }
    return n;
}

inline bool Has(const unsigned long long& n) { return n != 0; }
template <class Table, class Key> inline bool HasKey(const Table& t, const Key& nKey) { return Count(t, nKey) != 0; }
template <class Table, class Key> __forceinline bool HasPtr(const Table& t, const Key& nKey) { const unsigned long long n = Count(t, nKey); const unsigned long long& r = n; return r != 0; }
// 0x000000014013E710
bool sub_000000014013E710(unsigned char nFirst, unsigned int nSecond)
{
    const auto it = Find(g_00000001418FAFA8, nFirst);
    if (it != End(g_00000001418FAFA8))
    {
        const unsigned long long n = Count(it.pNode->tValue, nSecond);
        return n > 0;
    }
    return false;
}
