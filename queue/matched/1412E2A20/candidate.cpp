// iblis: std:c++17
struct Node_1412E2A20
{
    Node_1412E2A20* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Iterator_1412E2A20
{
    Node_1412E2A20* pNode;                  // 0x00
    Node_1412E2A20** ppBucket;              // 0x08
    Node_1412E2A20** ppEnd;                 // 0x10

    Iterator_1412E2A20(Node_1412E2A20* p, Node_1412E2A20** ppB, Node_1412E2A20** ppE) : pNode(p), ppBucket(ppB), ppEnd(ppE)
    {
    }
};

inline Iterator_1412E2A20 End_1412E2A20(Node_1412E2A20** pSlots, unsigned long long nSlots)
{
    return Iterator_1412E2A20(nullptr, pSlots + nSlots, pSlots + nSlots);
}

struct Map_1412E2A20
{
    char aUnknown00[0x18];
    unsigned long long nBuckets;            // 0x18
    Node_1412E2A20** pBuckets;              // 0x20

    Iterator_1412E2A20 sub_00000001412E2A20(unsigned long long nKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x00000001412E2A20
Iterator_1412E2A20 Map_1412E2A20::sub_00000001412E2A20(unsigned long long nKey)
{
    Node_1412E2A20** pSlots = pBuckets;
    long long nSlots = nBuckets;
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> Iterator_1412E2A20
    {
            if (!pSlots)
            {
                Node_1412E2A20** ppEnd = pSlots + nSlots;
                struct { Node_1412E2A20* pNode; } tNull = { nullptr };
                return Iterator_1412E2A20(tNull.pNode, ppEnd, ppEnd);
            }
            unsigned long long nHash = nKey;
            nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
            nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
            nHash = nHash ^ (nHash >> 33);
            unsigned long long nIndex = nHash & (nSlots - 1);
            Node_1412E2A20** ppSlot = &pSlots[nIndex];
            for (Node_1412E2A20* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
                ppSlot = &pNode->pNext;
            struct { Node_1412E2A20* pNode; } tFound = { *ppSlot };
            return Iterator_1412E2A20(tFound.pNode, pSlots + (tFound.pNode ? nIndex : nSlots), pSlots + nSlots);
    }();
}
