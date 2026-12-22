// The visited objects: slot 11 takes the arguments (called through its vcall thunk at 0x141372C84).
struct C_141372C84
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
    virtual void Slot10();
    virtual void Slot11(void* pFirst, void* pSecond);
};

struct Node_141379180
{
    Node_141379180* pNext;                  // 0x00
    C_141372C84* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141379180
{
    Node_141379180* pNode;
    Node_141379180** ppBucket;
    Node_141379180** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141379180& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_141379180
{
    void* pVtbl;                            // 0x00
    C_141372C84* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141379180** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x0000000141379180
void sub_0000000141379180(Group_141379180* pThis, void* pFirst, void* pSecond)
{
    void (C_141372C84::*pfnVisit)(void*, void*) = &C_141372C84::Slot11;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_141379180 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_141379180*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
        ++it;
    }
}

