struct Item_1413108F0;

struct Node_1413108F0
{
    Node_1413108F0* pNext;                  // 0x00
    Item_1413108F0* pValue;                    // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413108F0
{
    Node_1413108F0* pNode;
    Node_1413108F0** ppBucket;
    Node_1413108F0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1413108F0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
};

struct Group_1413108F0
{
    void* pVtbl;                            // 0x00
    Item_1413108F0* pFirst;                    // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413108F0** ppBuckets;             // 0x18
};

// Calls the function for the first member and then for every value in the map.
// 0x00000001413108F0
void sub_00000001413108F0(Group_1413108F0* pThis, void (*pfnVisit)(Item_1413108F0*))
{
    if (pThis->pFirst)
        pfnVisit(pThis->pFirst);
    if (!pThis->ppBuckets)
        return;
    Iterator_1413108F0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    // the scan may leave the node null, which the compiler must not see (docs/MATCHING_LESSONS.md, null tests)
    if (it.pNode <= (Node_1413108F0*)0)
        it.SkipEmpty();
    while (it.pNode)
    {
        pfnVisit(it.pNode->pValue);
        ++it;
    }
}

