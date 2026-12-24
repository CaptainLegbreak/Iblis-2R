struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    int nState;                                 // 0x10
};
struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10
};
struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    static unsigned long long Hash(unsigned long long x)
    {
        x ^= x >> 33;
        x *= 0xff51afd7ed558ccdULL;
        x ^= x >> 33;
        x *= 0xc4ceb9fe1a85ec53ULL;
        x ^= x >> 33;
        return x;
    }
    __forceinline static Node_1404A9D50** FindLink(Node_1404A9D50** ppLink, unsigned long long nKey)
    {
        for (Node_1404A9D50* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Iterator_1404A9D50 Find(unsigned long long nKey)
    {
        Iterator_1404A9D50 tResult;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nBuckets;
            tResult.ppEnd = ppBuckets + nBuckets;
            return tResult;
        }
        Node_1404A9D50** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        Node_1404A9D50* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nBuckets;
        return tResult;
    }
    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);   // 0x00000001404A9D50
};

struct Owner_1404A3290
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* pPeer;                              // 0x10
    void* pHost;                             // 0x18
    char pad0x20[0x38 - 0x20];
    Map_1404A9D50 tPending;                 // 0x38
    char pad0x50[0x20328 - 0x50];
    int n20328;                             // 0x20328

    bool HasHost() const { return nState == 2 && pHost != nullptr; }
    bool HasPeer() const { return nState == 2 && pPeer != nullptr; }
    void sub_00000001404A3290(unsigned long long nKey, void* pNewHost);
};

// In state 2 with no host yet, takes the host whose key is pending and drops the pending entry.
// 0x00000001404A3290
void Owner_1404A3290::sub_00000001404A3290(unsigned long long nKey, void* pNewHost)
{
    if (nState == 1)
        return;
    if (nState != 3)
    {
        if (nState == 2 && pHost)
            return;
    }
    else if (pPeer)
        return;
    if (!pNewHost || nState != 2)
        return;
    Iterator_1404A9D50 tIt = tPending.Find(nKey);
    if (!tIt.pNode || tIt.pNode->nState != 1)
        return;
    tPending.Erase(tIt);
    pHost = pNewHost;
}
