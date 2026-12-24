// iblis: std:c++17
struct Node_1412C2FA0
{
    Node_1412C2FA0* pNext;                  // 0x00
    void* pUnk08;                           // 0x08
    unsigned long long nKey;                // 0x10
};

struct Iterator_1412C2FA0
{
    Node_1412C2FA0* pNode;                  // 0x00
    Node_1412C2FA0** ppBucket;              // 0x08
    Node_1412C2FA0** ppEnd;                 // 0x10

    Iterator_1412C2FA0(Node_1412C2FA0* p, Node_1412C2FA0** ppB, Node_1412C2FA0** ppE)
    {
        pNode = p;
        ppEnd = ppE;
        ppBucket = ppB;
    }
};

struct Map_1412C2FA0
{
    unsigned long long nBuckets;            // 0x00
    Node_1412C2FA0** pBuckets;              // 0x08

    Iterator_1412C2FA0 sub_00000001412C2FA0(const unsigned long long& rKey);
};

// find(): the iterator of the key's node, or end() when the map has no node for it.
// 0x00000001412C2FA0
Iterator_1412C2FA0 Map_1412C2FA0::sub_00000001412C2FA0(const unsigned long long& rKey)
{
    if (!pBuckets)
        return Iterator_1412C2FA0(nullptr, pBuckets + nBuckets, pBuckets + nBuckets);
    unsigned long long nKey = rKey;
    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash = nHash ^ (nHash >> 33);
    unsigned long long nIndex = nHash & (nBuckets - 1);
    Node_1412C2FA0** ppSlot = &pBuckets[nIndex];
    for (Node_1412C2FA0* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    struct W_pFound_4 { Node_1412C2FA0* v; }; W_pFound_4 w_pFound; w_pFound.v = *ppSlot;
    return Iterator_1412C2FA0(w_pFound.v, pBuckets + (!w_pFound.v ? nBuckets : nIndex), pBuckets + nBuckets);
}
