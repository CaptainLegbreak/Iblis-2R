// The visited objects: slot 10 takes the arguments (called through its vcall thunk at 0x140A5C87C).
struct C_140A5C87C
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(void* pFirst, void* pSecond);
};

struct Node_14136CA00
{
    Node_14136CA00* pNext;                  // 0x00
    C_140A5C87C* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14136CA00
{
    Node_14136CA00* pNode;
    Node_14136CA00** ppBucket;
    Node_14136CA00** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14136CA00& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14136CA00
{
    void* pVtbl;                            // 0x00
    C_140A5C87C* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136CA00** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014136CA00
void sub_000000014136CA00(Group_14136CA00* pThis, void* pFirst, void* pSecond)
{
    void (C_140A5C87C::*pfnVisit)(void*, void*) = &C_140A5C87C::Slot10;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_14136CA00 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14136CA00*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
        ++it;
    }
}

