struct Node_141371730
{
    Node_141371730* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_141371730
{
    Node_141371730* pNode;                  // 0x00
    Node_141371730** ppBucket;              // 0x08
    Node_141371730** ppEnd;                 // 0x10

    Iterator_141371730(Node_141371730* p, Node_141371730** ppB, Node_141371730** ppE)
        : pNode(p), ppBucket(ppB), ppEnd(ppE)
    {
    }
};

struct Map_141371730
{
    char unk0x00[0x18];
    unsigned long long nBuckets;            // 0x18
    Node_141371730** pBuckets;              // 0x08

    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x0000000141371730
Iterator_141371730 Map_141371730::sub_0000000141371730(unsigned long long nKey)
{
    if (!pBuckets)
        return Iterator_141371730(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_141371730** ppSlot = &pBuckets[nIndex];
    for (Node_141371730* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    Node_141371730* pFound = *ppSlot;
    return Iterator_141371730(pFound, pBuckets + (!pFound ? nBuckets : nIndex), pBuckets + nBuckets);
}
