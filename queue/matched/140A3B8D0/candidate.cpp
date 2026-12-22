struct Value_140A3B8D0
{
    char pad_00[0x28];
    void* pOwner;                           // 0x28
};

struct Node_140A3B8D0
{
    Node_140A3B8D0* pNext;                  // 0x00
    Value_140A3B8D0* pValue;                // 0x08
};

struct Table_140A3B8D0
{
    char pad_000[0x1c8];
    unsigned long long nBucketCount;        // 0x1c8
    Node_140A3B8D0** ppBuckets;             // 0x1d0
};

struct Iterator_140A3B8D0
{
    Node_140A3B8D0* pNode;
    Node_140A3B8D0** ppBucket;
    Node_140A3B8D0** ppEnd;

    Iterator_140A3B8D0(Node_140A3B8D0** ppBegin, Node_140A3B8D0** ppEndIn)
        : pNode(*ppBegin), ppBucket(ppBegin), ppEnd(ppEndIn)
    {
        if ((unsigned long long)pNode <= 0)
            SkipEmpty();
    }

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }

    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

// Points every value in the table back at pOwner.
// 0x0000000140A3B8D0
void sub_0000000140A3B8D0(void* pThis, Table_140A3B8D0* pTable, void* pOwner)
{
    if (!pTable->ppBuckets)
        return;
    for (Iterator_140A3B8D0 it(pTable->ppBuckets, pTable->ppBuckets + pTable->nBucketCount); it.pNode; it.Next())
        it.pNode->pValue->pOwner = pOwner;
}
