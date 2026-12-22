// The visited objects: slot 13 takes the arguments (called through its vcall thunk at 0x140519ED8).
struct C_140519ED8
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* pFirst, void* pSecond, void* pThird);
};

struct Node_1413320F0
{
    Node_1413320F0* pNext;                  // 0x00
    C_140519ED8* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413320F0
{
    Node_1413320F0* pNode;
    Node_1413320F0** ppBucket;
    Node_1413320F0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1413320F0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_1413320F0
{
    void* pVtbl;                            // 0x00
    C_140519ED8* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413320F0** ppBuckets;             // 0x18
};

// Passes the arguments on to the first member and then to every value in the map.
// 0x00000001413320F0
void sub_00000001413320F0(Group_1413320F0* pThis, void* pFirst, void* pSecond, void* pThird)
{
    void (C_140519ED8::*pfnVisit)(void*, void*, void*) = &C_140519ED8::Slot13;
    if (pThis->pFirst)
        (pThis->pFirst->*pfnVisit)(pFirst, pSecond, pThird);
    if (!pThis->ppBuckets)
        return;
    Iterator_1413320F0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_1413320F0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond, pThird);
        ++it;
    }
}
