// The visited objects: slot 2 takes the arguments (called through its vcall thunk at 0x140519EA4).
struct C_140519EA4
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void* p0, void* p1, void* p2);
};

struct Node_14135EB10
{
    Node_14135EB10* pNext;                  // 0x00
    C_140519EA4* pValue;                    // 0x08
};

struct Group_14135EB10
{
    void* pVtbl;                            // 0x00
    C_140519EA4* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14135EB10** ppBuckets;             // 0x18
};
// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_14135EB10
{
    Node_14135EB10* pNode;
    Node_14135EB10** ppBucket;
    Node_14135EB10** ppEnd;

    Iterator_14135EB10& operator++()
    {
        if (pNode)
        {
            pNode = pNode->pNext;
            if (pNode)
                return *this;
        }
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
        return *this;
    }
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x000000014135EB10
void sub_000000014135EB10(Group_14135EB10* pThis, void* p0, void* p1, void* p2)
{
    void (C_140519EA4::*pfnVisit)(void*, void*, void*) = &C_140519EA4::Slot2;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(p0, p1, p2);
    if (!pThis->ppBuckets)
        return;
    Iterator_14135EB10 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    if (!it.pNode)
        ++it;
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(p0, p1, p2);
        ++it;
    }
}

