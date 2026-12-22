// The visited objects: slot 6 takes the arguments (called through its vcall thunk at 0x140519EB4).
struct C_140519EB4
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6(void* pFirst, void* pSecond, void* pThird);
};

struct Node_14135ECD0
{
    Node_14135ECD0* pNext;                  // 0x00
    C_140519EB4* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14135ECD0
{
    Node_14135ECD0* pNode;
    Node_14135ECD0** ppBucket;
    Node_14135ECD0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_14135ECD0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_14135ECD0
{
    void* pVtbl;                            // 0x00
    C_140519EB4* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14135ECD0** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014135ECD0
void sub_000000014135ECD0(Group_14135ECD0* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_140519EB4::*pfnVisit)(void*, void*, void*) = &C_140519EB4::Slot6;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_14135ECD0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_14135ECD0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}

