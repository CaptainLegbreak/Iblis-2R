struct C_140519EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pFirst, int nSecond, void* pThird, void* pFourth);
};

struct Node_141378FA0
{
    Node_141378FA0* pNext;          // 0x00
    C_140519EE0* pListener;         // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141378FA0
{
    Node_141378FA0* pNode;
    Node_141378FA0** ppBucket;
    Node_141378FA0** ppEnd;

    Iterator_141378FA0() {}
    Iterator_141378FA0(Node_141378FA0* pNodeIn, Node_141378FA0** ppBucketIn, Node_141378FA0** ppEndIn)
        : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn)
    {
        if (!pNode)
            ++*this;
    }

    Iterator_141378FA0& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

struct HashMap_141378FA0
{
    unsigned long long nBuckets;        // 0x00
    Node_141378FA0** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    Iterator_141378FA0 Begin()
    {
        if (!ppBuckets)
            return End();
        return Iterator_141378FA0(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
    }
    Iterator_141378FA0 End()
    {
        Iterator_141378FA0 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// A primary listener plus a set of listeners; an event goes to the primary first, then to each of the others.
struct Broadcaster_141378FA0
{
    char gap00[8];
    C_140519EE0* pPrimary;              // 0x08
    HashMap_141378FA0 tListeners;       // 0x10

    template <class F, class... A>
    void Broadcast(F pfn, A... args)
    {
        if (pPrimary)
            (pPrimary->*pfn)(args...);
        for (Iterator_141378FA0 it = tListeners.Begin(); it.pNode; ++it)
            (it.pNode->pListener->*pfn)(args...);
    }

    void sub_0000000141378FA0(void* pFirst, int nSecond, void* pThird, void* pFourth);
};

// Sends the listeners' slot-5 event with the four arguments.
// 0x0000000141378FA0
void Broadcaster_141378FA0::sub_0000000141378FA0(void* pFirst, int nSecond, void* pThird, void* pFourth)
{
    Broadcast(&C_140519EE0::Slot5, pFirst, nSecond, pThird, pFourth);
}
