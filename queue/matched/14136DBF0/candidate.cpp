// The visited objects: slot 9 takes the arguments (called through its vcall thunk at 0x140F69F18).
struct C_140F69F18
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
    virtual void Slot9(void* pFirst, void* pSecond);
};

struct Node_14136DBF0
{
    Node_14136DBF0* pNext;                  // 0x00
    C_140F69F18* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14136DBF0
{
    Node_14136DBF0* pNode;
    Node_14136DBF0** ppBucket;
    Node_14136DBF0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14136DBF0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14136DBF0
{
    void* pVtbl;                            // 0x00
    C_140F69F18* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136DBF0** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014136DBF0
void sub_000000014136DBF0(Group_14136DBF0* pThis, void* pFirst, void* pSecond)
{
    void (C_140F69F18::*pfnVisit)(void*, void*) = &C_140F69F18::Slot9;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_14136DBF0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14136DBF0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
        ++it;
    }
}

