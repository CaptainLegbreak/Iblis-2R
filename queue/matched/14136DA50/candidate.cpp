// The visited objects: slot 3 takes the arguments (called through its vcall thunk at 0x140519ED8).
struct C_140519ED8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* pFirst, int nSecond);
};

struct Node_14136DA50
{
    Node_14136DA50* pNext;                  // 0x00
    C_140519ED8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14136DA50
{
    Node_14136DA50* pNode;
    Node_14136DA50** ppBucket;
    Node_14136DA50** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14136DA50& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14136DA50
{
    void* pVtbl;                            // 0x00
    C_140519ED8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136DA50** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014136DA50
void sub_000000014136DA50(Group_14136DA50* pThis, void* pFirst, int nSecond)
{
    void (C_140519ED8::*pfnVisit)(void*, int) = &C_140519ED8::Slot3;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, nSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_14136DA50 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14136DA50*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, nSecond);
        ++it;
    }
}

