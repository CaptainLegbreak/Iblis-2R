// The visited objects: slot 4 takes the arguments (called through its vcall thunk at 0x140519ED0).
struct C_140519ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void* pFirst);
};

struct Node_141331F60
{
    Node_141331F60* pNext;                  // 0x00
    C_140519ED0* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141331F60
{
    Node_141331F60* pNode;
    Node_141331F60** ppBucket;
    Node_141331F60** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_141331F60& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_141331F60
{
    void* pVtbl;                            // 0x00
    C_140519ED0* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141331F60** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x0000000141331F60
void sub_0000000141331F60(Group_141331F60* pThis, void* pFirst)
{
    void (C_140519ED0::*pfnVisit)(void*) = &C_140519ED0::Slot4;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst);
    if (!pThis->ppBuckets)
        return;
    Iterator_141331F60 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_141331F60*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst);
        ++it;
    }
}
