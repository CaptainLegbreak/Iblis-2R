// The visited objects: slot 7 takes the arguments (called through its vcall thunk at 0x140519EE8).
struct C_140519EE8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7(void* pFirst, void* pSecond, void* pThird);
};

struct Node_14136DB20
{
    Node_14136DB20* pNext;                  // 0x00
    C_140519EE8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14136DB20
{
    Node_14136DB20* pNode;
    Node_14136DB20** ppBucket;
    Node_14136DB20** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14136DB20& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14136DB20
{
    void* pVtbl;                            // 0x00
    C_140519EE8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136DB20** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014136DB20
void sub_000000014136DB20(Group_14136DB20* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_140519EE8::*pfnVisit)(void*, void*, void*) = &C_140519EE8::Slot7;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_14136DB20 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14136DB20*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}

