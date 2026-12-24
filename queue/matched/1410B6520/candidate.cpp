// iblis: std:c++17
struct Node_1410B6520
{
    Node_1410B6520* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
};

struct Iterator_1410B6520
{
    Node_1410B6520* pNode;                  // 0x00
    Node_1410B6520** ppBucket;              // 0x08
    Node_1410B6520** ppEnd;                 // 0x10

    Iterator_1410B6520(Node_1410B6520* p, Node_1410B6520** ppB, Node_1410B6520** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_1410B6520
{
    unsigned long long nBuckets;            // 0x00
    Node_1410B6520** pBuckets;              // 0x08

    Iterator_1410B6520 sub_00000001410B6520(const unsigned int& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x00000001410B6520
Iterator_1410B6520 Map_1410B6520::sub_00000001410B6520(const unsigned int& rKey)
{
    if (!pBuckets)
        return Iterator_1410B6520(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned int nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_1410B6520** ppSlot = &pBuckets[nIndex];
    [&]() { for (Node_1410B6520* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext; }();
    struct W_pFound_4 { Node_1410B6520* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_1410B6520(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
