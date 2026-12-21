void sub_0000000140519EAC(void* pValue, void* pVisitor);   // 0x0000000140519EAC
// iblis: differs the other unit only takes the function's address; called here with the value and the visitor

struct Node_000000014135FFC0
{
    Node_000000014135FFC0* pNext;           // 0x00
    void* pValue;                           // 0x08
};

struct Table_000000014135FFC0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_000000014135FFC0** ppBuckets;      // 0x18
};

struct Iterator_000000014135FFC0
{
    Node_000000014135FFC0* pNode;
    Node_000000014135FFC0** ppBucket;
    Node_000000014135FFC0** ppEnd;

    Iterator_000000014135FFC0(Node_000000014135FFC0** ppFirst, Node_000000014135FFC0** ppLast)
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
// 0x000000014135FFC0
void sub_000000014135FFC0(Table_000000014135FFC0* pThis, void* pVisitor)
{
    if (pThis->pFirst)
        sub_0000000140519EAC(pThis->pFirst, pVisitor);
    if (!pThis->ppBuckets)
        return;
    for (Iterator_000000014135FFC0 it(pThis->ppBuckets, pThis->ppBuckets + pThis->nBuckets); it.pNode; ++it)
        sub_0000000140519EAC(it.pNode->pValue, pVisitor);
}
