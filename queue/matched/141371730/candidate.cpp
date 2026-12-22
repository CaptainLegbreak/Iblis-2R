// iblis: std:c++17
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

    Iterator_141371730(Node_141371730* p, Node_141371730** ppB, Node_141371730** ppE) : pNode(p), ppBucket(ppB), ppEnd(ppE)
    {
    }
};

inline Iterator_141371730 End_141371730(Node_141371730** pSlots, unsigned long long nSlots)
{
    return Iterator_141371730(nullptr, pSlots + nSlots, pSlots + nSlots);
}

struct Map_141371730
{
    char aUnknown00[0x18];
    unsigned long long nBuckets;            // 0x18
    Node_141371730** pBuckets;              // 0x20

    Iterator_141371730 sub_0000000141371730(unsigned long long nKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x0000000141371730
Iterator_141371730 Map_141371730::sub_0000000141371730(unsigned long long nKey)
{
    Node_141371730** pSlots = pBuckets;
    long long nSlots = nBuckets;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Iterator_141371730
    {
            if (!pSlots)
            {
                Node_141371730** ppEnd = pSlots + nSlots;
                struct { Node_141371730* pNode; } tNull = { nullptr };
                return Iterator_141371730(tNull.pNode, ppEnd, ppEnd);
            }
            unsigned long long nHash = nKey;
            nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
            nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
            nHash = nHash ^ (nHash >> 33);
            unsigned long long nIndex = nHash & (nSlots - 1);
            Node_141371730** ppSlot = &pSlots[nIndex];
            for (Node_141371730* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
                ppSlot = &pNode->pNext;
            struct { Node_141371730* pNode; } tFound = { *ppSlot };
            return Iterator_141371730(tFound.pNode, pSlots + (tFound.pNode ? nIndex : nSlots), pSlots + nSlots);
    }();
}
