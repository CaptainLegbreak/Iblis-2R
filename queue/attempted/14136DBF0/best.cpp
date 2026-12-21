void sub_0000000140F69F18(void* pValue, void* pVisitor, void* pContext);   // 0x0000000140F69F18
// iblis: differs the other unit only takes the function's address; called here with the value and the visitor

struct Node_000000014136DBF0
{
    Node_000000014136DBF0* pNext;           // 0x00
    void* pValue;                           // 0x08
};

struct Table_000000014136DBF0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_000000014136DBF0** ppBuckets;      // 0x18
};

struct Iterator_000000014136DBF0
{
    Node_000000014136DBF0* pNode;
    Node_000000014136DBF0** ppBucket;
    Node_000000014136DBF0** ppEnd;

    Iterator_000000014136DBF0(Node_000000014136DBF0** ppFirst, Node_000000014136DBF0** ppLast)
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
// 0x000000014136DBF0
void sub_000000014136DBF0(Table_000000014136DBF0* pThis, void* pVisitor, void* pContext)
{
    if (pThis->pFirst)
        sub_0000000140F69F18(pThis->pFirst, pVisitor, pContext);
    if (!pThis->ppBuckets)
        return;
    for (Iterator_000000014136DBF0 it(pThis->ppBuckets, pThis->ppBuckets + pThis->nBuckets); it.pNode; ++it)
        sub_0000000140F69F18(it.pNode->pValue, pVisitor, pContext);
}
