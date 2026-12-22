// The visited objects: slot 3 takes the arguments (called through its vcall thunk at 0x140519EA4).
struct C_140519EA4
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* pFirst, void* pSecond);
};

struct Node_141332020
{
    Node_141332020* pNext;                  // 0x00
    C_140519EA4* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141332020
{
    Node_141332020* pNode;
    Node_141332020** ppBucket;
    Node_141332020** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141332020& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_141332020
{
    void* pVtbl;                            // 0x00
    C_140519EA4* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141332020** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x0000000141332020
void sub_0000000141332020(Group_141332020* pThis, void* pFirst, void* pSecond)
{
    void (C_140519EA4::*pfnVisit)(void*, void*) = &C_140519EA4::Slot3;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_141332020 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_141332020*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
        ++it;
    }
}
