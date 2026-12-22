struct Node_140518110
{
    Node_140518110* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
    int nState;                                 // 0x10
};
struct Iterator_140518110
{
    Node_140518110* pNode;                      // 0x00
    Node_140518110** ppBucket;                  // 0x08
    Node_140518110** ppEnd;                     // 0x10
};
struct Map_140518110
{
    unsigned long long nBuckets;                // 0x00
    Node_140518110** ppBuckets;                 // 0x08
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
    __forceinline static Node_140518110** FindLink(Node_140518110** ppLink, unsigned long long nKey)
    {
        for (Node_140518110* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return ppLink;
    }
    __forceinline Iterator_140518110 Find(unsigned long long nKey)
    {
        Iterator_140518110 tResult;
        if (!ppBuckets)
        {
            tResult.pNode = nullptr;
            tResult.ppBucket = ppBuckets + nBuckets;
            tResult.ppEnd = ppBuckets + nBuckets;
            return tResult;
        }
        Node_140518110** ppBucket = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        Node_140518110* pNode = *FindLink(ppBucket, nKey);
        if (!pNode)
            ppBucket = ppBuckets + nBuckets;
        tResult.pNode = pNode;
        tResult.ppBucket = ppBucket;
        tResult.ppEnd = ppBuckets + nBuckets;
        return tResult;
    }
    Iterator_140518110 Erase(Iterator_140518110 tWhere);   // 0x0000000140518110
};

struct Owner_1404F0150
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    void* p10;                              // 0x10
    unsigned long long q18;                 // 0x18
    char pad0x20[0x38 - 0x20];
    Map_140518110 tPending;                 // 0x38
    char pad0x50[0x20328 - 0x50];
    int n20328;                             // 0x20328

    bool HasHost() const { return nState == 2 && q18 != 0; }
    bool HasPeer() const { return nState == 3 && p10 != nullptr; }
    void sub_00000001404F0150(unsigned long long nKey, void* pPeer);
};

// In state 3 with no peer yet, takes the peer whose key is pending and drops the pending entry.
// 0x00000001404F0150
void Owner_1404F0150::sub_00000001404F0150(unsigned long long nKey, void* pPeer)
{
    if (nState == 1)
        return;
    if (nState != 3)
    {
        if (nState == 2 && q18)
            return;
    }
    else if (p10)
        return;
    if (!pPeer || nState != 3)
        return;
    Iterator_140518110 tIt = tPending.Find(nKey);
    if (!tIt.pNode)
        return;
    if (tIt.pNode->nState == 1 || tIt.pNode->nState == 3)
    {
        p10 = pPeer;
        n20328 = 1;
    }
    tPending.Erase(tIt);
}
