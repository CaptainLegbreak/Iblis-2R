// The visited objects: slot 13 takes the arguments (called through its vcall thunk at 0x141372C8C).
struct C_141372C8C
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* pFirst, void* pSecond, void* pThird);
};

struct Node_14136DDB0
{
    Node_14136DDB0* pNext;                  // 0x00
    C_141372C8C* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14136DDB0
{
    Node_14136DDB0* pNode;
    Node_14136DDB0** ppBucket;
    Node_14136DDB0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14136DDB0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14136DDB0
{
    void* pVtbl;                            // 0x00
    C_141372C8C* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136DDB0** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014136DDB0
void sub_000000014136DDB0(Group_14136DDB0* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_141372C8C::*pfnVisit)(void*, void*, void*) = &C_141372C8C::Slot13;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_14136DDB0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14136DDB0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}

