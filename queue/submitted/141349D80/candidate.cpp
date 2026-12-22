// iblis: std:c++17
struct Node_141349D80
{
    Node_141349D80* pNext;                  // 0x00
    void* pUnk08;                           // 0x08
    unsigned long long nKey;                // 0x10
};

struct Iterator_141349D80
{
    Node_141349D80* pNode;                  // 0x00
    Node_141349D80** ppBucket;              // 0x08
    Node_141349D80** ppEnd;                 // 0x10

    Iterator_141349D80(Node_141349D80* p, Node_141349D80** ppB, Node_141349D80** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_141349D80
{
    unsigned long long nBuckets;            // 0x00
    Node_141349D80** pBuckets;              // 0x08

    Iterator_141349D80 sub_0000000141349D80(const unsigned long long& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x0000000141349D80
Iterator_141349D80 Map_141349D80::sub_0000000141349D80(const unsigned long long& rKey)
{
    if (!pBuckets)
        return Iterator_141349D80(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned long long nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_141349D80** ppSlot = &pBuckets[nIndex];
    for (Node_141349D80* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    struct W_pFound_4 { Node_141349D80* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_141349D80(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
