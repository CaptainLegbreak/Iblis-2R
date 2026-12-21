void sub_0000000140A5C87C(void* pValue, void* pVisitor);   // 0x0000000140A5C87C
// iblis: differs the other unit only takes the function's address; called here with the value and the visitor

struct Node_00000001413603D0
{
    Node_00000001413603D0* pNext;           // 0x00
    void* pValue;                           // 0x08
};

struct Table_00000001413603D0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_00000001413603D0** ppBuckets;      // 0x18
};

struct Iterator_00000001413603D0
{
    Node_00000001413603D0* pNode;
    Node_00000001413603D0** ppBucket;
    Node_00000001413603D0** ppEnd;

    Iterator_00000001413603D0(Node_00000001413603D0** ppFirst, Node_00000001413603D0** ppLast)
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
// 0x00000001413603D0
void sub_00000001413603D0(Table_00000001413603D0* pThis, void* pVisitor)
{
    if (pThis->pFirst)
        sub_0000000140A5C87C(pThis->pFirst, pVisitor);
    if (!pThis->ppBuckets)
        return;
    for (Iterator_00000001413603D0 it(pThis->ppBuckets, pThis->ppBuckets + pThis->nBuckets); it.pNode; ++it)
        sub_0000000140A5C87C(it.pNode->pValue, pVisitor);
}
