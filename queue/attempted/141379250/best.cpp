struct C_141372CA8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pFirst, long long nSecond, void* pThird, void* pFourth);
};

struct Node_141379250
{
    Node_141379250* pNext;          // 0x00
    C_141372CA8* pListener;         // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141379250
{
    Node_141379250* pNode;
    Node_141379250** ppBucket;
    Node_141379250** ppEnd;

    Iterator_141379250() {}
    Iterator_141379250(Node_141379250* pNodeIn, Node_141379250** ppBucketIn, Node_141379250** ppEndIn)
        : pNode(pNodeIn), ppBucket(ppBucketIn), ppEnd(ppEndIn)
    {
        if (!pNode)
            ++*this;
    }

    Iterator_141379250& operator++()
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

struct HashMap_141379250
{
    unsigned long long nBuckets;        // 0x00
    Node_141379250** ppBuckets;         // 0x08
    unsigned long long nCount;          // 0x10

    Iterator_141379250 Begin()
    {
        if (!ppBuckets)
            return End();
        return Iterator_141379250(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
    }
    Iterator_141379250 End()
    {
        Iterator_141379250 tEnd;
        tEnd.pNode = 0;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// A primary listener plus a set of listeners; an event goes to the primary first, then to each of the others.
struct Broadcaster_141379250
{
    char gap00[8];
    C_141372CA8* pPrimary;              // 0x08
    HashMap_141379250 tListeners;       // 0x10

    template <class F, class... A>
    void Broadcast(F pfn, A... args)
    {
        if (pPrimary)
            (pPrimary->*pfn)(args...);
        for (Iterator_141379250 it = tListeners.Begin(); it.pNode; ++it)
            (it.pNode->pListener->*pfn)(args...);
    }

    void sub_0000000141379250(void* pFirst, long long nSecond, void* pThird, void* pFourth);
};

// Sends the listeners' slot-5 event with the four arguments.
// 0x0000000141379250
void Broadcaster_141379250::sub_0000000141379250(void* pFirst, long long nSecond, void* pThird, void* pFourth)
{
    Broadcast(&C_141372CA8::Slot5, pFirst, nSecond, pThird, pFourth);
}
