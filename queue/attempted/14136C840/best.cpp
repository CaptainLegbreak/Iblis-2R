struct C_140519EAC
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pFirst, void* pSecond);
};
// iblis: differs slot 4 called through its vcall thunk 0x140519EAC with this function's two arguments

struct Node_14136C840
{
    Node_14136C840* pNext;                  // 0x00
    C_140519EAC* pListener;                 // 0x08
};

struct Iterator_14136C840
{
    Node_14136C840* pNode;
    Node_14136C840** ppBucket;
    Node_14136C840** ppEnd;

    Iterator_14136C840(Node_14136C840** ppBegin, Node_14136C840** ppEndIn) : pNode(*ppBegin), ppBucket(ppBegin), ppEnd(ppEndIn)
    {
        if (!pNode)
            NextBucket();
    }
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    void operator++()
    {
        pNode = pNode->pNext;
        if (pNode)
            return;
        NextBucket();
    }
    bool operator!=(const Iterator_14136C840& tOther) const { return pNode != tOther.pNode; }
};

struct Broadcaster_14136C840
{
    void* pVtbl;                            // 0x00
    C_140519EAC* pOwner;                    // 0x08
    unsigned long long nBucketCount;        // 0x10
    Node_14136C840** pBuckets;              // 0x18

    template <void (C_140519EAC::*F)(void*, void*)>
    void Broadcast(void* pFirst, void* pSecond)
    {
        if (pOwner)
            (pOwner->*F)(pFirst, pSecond);
        if (!pBuckets)
            return;
        Iterator_14136C840 it(pBuckets, pBuckets + nBucketCount);
        if (!it.pNode)
            return;
        do
        {
            (it.pNode->pListener->*F)(pFirst, pSecond);
            ++it;
        }
        while (it.pNode);
    }
};

// Sends slot 4 with the two arguments to the owner and to every listener in the table.
// 0x000000014136C840
void sub_000000014136C840(Broadcaster_14136C840* pThis, void* pFirst, void* pSecond)
{
    pThis->Broadcast<&C_140519EAC::Slot4>(pFirst, pSecond);
}
