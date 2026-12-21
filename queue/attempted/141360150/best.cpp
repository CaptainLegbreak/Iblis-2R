void sub_0000000140519EB4(void* pValue, void* pVisitor, void* pContext);   // 0x0000000140519EB4
// iblis: differs the other unit only takes the function's address; called here with the value and the visitor

struct Node_0000000141360150
{
    Node_0000000141360150* pNext;           // 0x00
    void* pValue;                           // 0x08
};

struct Table_0000000141360150
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_0000000141360150** ppBuckets;      // 0x18
};

struct Iterator_0000000141360150
{
    Node_0000000141360150* pNode;
    Node_0000000141360150** ppBucket;
    Node_0000000141360150** ppEnd;

    Iterator_0000000141360150(Node_0000000141360150** ppFirst, Node_0000000141360150** ppLast)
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
// 0x0000000141360150
void sub_0000000141360150(Table_0000000141360150* pThis, void* pVisitor, void* pContext)
{
    if (pThis->pFirst)
        sub_0000000140519EB4(pThis->pFirst, pVisitor, pContext);
    if (!pThis->ppBuckets)
        return;
    for (Iterator_0000000141360150 it(pThis->ppBuckets, pThis->ppBuckets + pThis->nBuckets); it.pNode; ++it)
        sub_0000000140519EB4(it.pNode->pValue, pVisitor, pContext);
}
