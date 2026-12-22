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
    virtual void Slot7(void* pFirst, void* pSecond);
};

struct Node_141360220
{
    Node_141360220* pNext;                  // 0x00
    C_140519EE8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141360220
{
    Node_141360220* pNode;
    Node_141360220** ppBucket;
    Node_141360220** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141360220& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_141360220
{
    void* pVtbl;                            // 0x00
    C_140519EE8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141360220** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x0000000141360220
void sub_0000000141360220(Group_141360220* pThis, void* pFirst, void* pSecond)
{
    void (C_140519EE8::*pfnVisit)(void*, void*) = &C_140519EE8::Slot7;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond);
    if (!pThis->ppBuckets)
        return;
    Iterator_141360220 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_141360220*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
        ++it;
    }
}

