struct Node_00000001413344F0
{
    Node_00000001413344F0* pNext;           // 0x00
    void* pValue;                           // 0x08
};

struct Table_00000001413344F0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_00000001413344F0** ppBuckets;      // 0x18
};

struct Iterator_00000001413344F0
{
    Node_00000001413344F0* pNode;
    Node_00000001413344F0** ppBucket;
    Node_00000001413344F0** ppEnd;

    Iterator_00000001413344F0(Node_00000001413344F0** ppFirst, Node_00000001413344F0** ppLast)
        : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            NextBucket();
    }
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void operator++()
    {
        pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
    }
};

// Visits the first value and then every value of the chained hash table.
// 0x00000001413344F0
void sub_00000001413344F0(Table_00000001413344F0* pThis, void (*pfnVisit)(void* pValue, void* pContext), void* pUnused, void** ppContext)
{
    if (pThis->pFirst)
        pfnVisit(pThis->pFirst, *ppContext);
    if (!pThis->ppBuckets)
        return;
    for (Iterator_00000001413344F0 it(pThis->ppBuckets, pThis->ppBuckets + pThis->nBuckets); it.pNode; ++it)
        pfnVisit(it.pNode->pValue, *ppContext);
}
