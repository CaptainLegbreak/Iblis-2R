// The visited objects: slot 3 takes the arguments (called through its vcall thunk at 0x140519ED0).
struct C_140519ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* pFirst, void* pSecond, void* pThird);
};

struct Node_1413686E0
{
    Node_1413686E0* pNext;                  // 0x00
    C_140519ED0* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413686E0
{
    Node_1413686E0* pNode;
    Node_1413686E0** ppBucket;
    Node_1413686E0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1413686E0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_1413686E0
{
    void* pVtbl;                            // 0x00
    C_140519ED0* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413686E0** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x00000001413686E0
void sub_00000001413686E0(Group_1413686E0* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_140519ED0::*pfnVisit)(void*, void*, void*) = &C_140519ED0::Slot3;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_1413686E0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_1413686E0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}
