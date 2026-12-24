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

struct State_1404A1590;
void sub_00000001404A1590(State_1404A1590* pState);   // 0x00000001404A1590
// The object as its listener base sees it; the whole object starts 8 bytes before.
struct Listener_1404A2E40
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    char pad0x10[0x38 - 0x10];
    Map_1404A9D50 tPending;                 // 0x38
    char pad0x50[0x2E8 - 0x50];
    bool bReady;                            // 0x2E8
    void sub_00000001404A2E40(unsigned long long nKey);
};
struct Owner_1404A2E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Fail();
    Listener_1404A2E40 tListener;           // 0x08
};
// In state 3, for a pending key: gives up when not ready, goes on when the entry's own state is 2, else drops the entry.
// 0x00000001404A2E40
void Listener_1404A2E40::sub_00000001404A2E40(unsigned long long nKey)
{
    if (nState != 3)
        return;
    Owner_1404A2E40* const pOwner = reinterpret_cast<Owner_1404A2E40*>(reinterpret_cast<char*>(this) - 8);
    Iterator_1404A9D50 tIt = tPending.Find(nKey);
    if (!tIt.pNode)
        return;
    if (!bReady)
        pOwner->Fail();
    else if (tIt.pNode->nState == 2)
        sub_00000001404A1590(reinterpret_cast<State_1404A1590*>(pOwner));
    else
        tPending.Erase(tIt);
}
