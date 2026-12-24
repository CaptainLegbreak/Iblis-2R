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

struct State_1404EE360;
void sub_00000001404EE360(State_1404EE360* pState);   // 0x00000001404EE360
// The object as its listener base sees it; the whole object starts 8 bytes before.
struct Listener_1404EFE40
{
    char pad0x00[0x0C];
    int nState;                             // 0x0C
    char pad0x10[0x38 - 0x10];
    Map_140518110 tPending;                 // 0x38
    char pad0x50[0x2E8 - 0x50];
    bool bReady;                            // 0x2E8
    void sub_00000001404EFE40(unsigned long long nKey);
};
struct Owner_1404EFE40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Fail();
    Listener_1404EFE40 tListener;           // 0x08
};
// In state 3, for a pending key: gives up when not ready, goes on when the entry's own state is 2, else drops the entry.
// 0x00000001404EFE40
void Listener_1404EFE40::sub_00000001404EFE40(unsigned long long nKey)
{
    if (nState != 3)
        return;
    Owner_1404EFE40* const pOwner = reinterpret_cast<Owner_1404EFE40*>(reinterpret_cast<char*>(this) - 8);
    Iterator_140518110 tIt = tPending.Find(nKey);
    if (!tIt.pNode)
        return;
    if (!bReady)
        pOwner->Fail();
    else if (tIt.pNode->nState == 2)
        sub_00000001404EE360(reinterpret_cast<State_1404EE360*>(pOwner));
    else
        tPending.Erase(tIt);
}
