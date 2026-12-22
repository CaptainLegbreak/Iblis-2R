// The visited objects: slot 5 takes the arguments (called through its vcall thunk at 0x140519EE0).
struct C_140519EE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* pFirst);
};

struct Node_141368950
{
    Node_141368950* pNext;                  // 0x00
    C_140519EE0* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141368950
{
    Node_141368950* pNode;
    Node_141368950** ppBucket;
    Node_141368950** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141368950& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_141368950
{
    void* pVtbl;                            // 0x00
    C_140519EE0* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141368950** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x0000000141368950
void sub_0000000141368950(Group_141368950* pThis, void* pFirst)
{
    void (C_140519EE0::*pfnVisit)(void*) = &C_140519EE0::Slot5;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst);
    if (!pThis->ppBuckets)
        return;
    Iterator_141368950 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_141368950*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst);
        ++it;
    }
}

