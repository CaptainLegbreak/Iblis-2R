// iblis: std:c++17
struct Node_14113AB60
{
    Node_14113AB60* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
};

struct Iterator_14113AB60
{
    Node_14113AB60* pNode;                  // 0x00
    Node_14113AB60** ppBucket;              // 0x08
    Node_14113AB60** ppEnd;                 // 0x10

    Iterator_14113AB60(Node_14113AB60* p, Node_14113AB60** ppB, Node_14113AB60** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_14113AB60
{
    unsigned long long nBuckets;            // 0x00
    Node_14113AB60** pBuckets;              // 0x08

    Iterator_14113AB60 sub_000000014113AB60(const unsigned int& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x000000014113AB60
Iterator_14113AB60 Map_14113AB60::sub_000000014113AB60(const unsigned int& rKey)
{
    if (!pBuckets)
        return Iterator_14113AB60(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned int nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_14113AB60** ppSlot = &pBuckets[nIndex];
    [&]() { for (Node_14113AB60* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext; }();
    struct W_pFound_4 { Node_14113AB60* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_14113AB60(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
