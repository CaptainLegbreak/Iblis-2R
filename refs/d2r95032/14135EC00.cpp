// The visited objects: slot 4 takes the arguments (called through its vcall thunk at 0x140519EAC).
struct C_140519EAC
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pFirst, void* pSecond, void* pThird);
};

struct Node_14135EC00
{
    Node_14135EC00* pNext;                  // 0x00
    C_140519EAC* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14135EC00
{
    Node_14135EC00* pNode;
    Node_14135EC00** ppBucket;
    Node_14135EC00** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14135EC00& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14135EC00
{
    void* pVtbl;                            // 0x00
    C_140519EAC* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14135EC00** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014135EC00
void sub_000000014135EC00(Group_14135EC00* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_140519EAC::*pfnVisit)(void*, void*, void*) = &C_140519EAC::Slot4;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_14135EC00 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14135EC00*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}

