// The visited objects: slot 3 takes the arguments (called through its vcall thunk at 0x1404ABB48).
struct C_1404ABB48
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* pFirst, int nSecond);
};

struct Node_1412DEF10
{
    Node_1412DEF10* pNext;                  // 0x00
    C_1404ABB48* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1412DEF10
{
    Node_1412DEF10* pNode;
    Node_1412DEF10** ppBucket;
    Node_1412DEF10** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1412DEF10& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_1412DEF10
{
    void* pVtbl;                            // 0x00
    C_1404ABB48* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412DEF10** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x00000001412DEF10
void sub_00000001412DEF10(Group_1412DEF10* pThis, void* pFirst, int nSecond)
{
    void (C_1404ABB48::*pfnVisit)(void*, int) = &C_1404ABB48::Slot3;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, nSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_1412DEF10 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_1412DEF10*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, nSecond);
        ++it;
    }
}

