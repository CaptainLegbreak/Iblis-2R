struct Value_1409AE7B0
{
    char pad_00[0x38];
    void* pOwner;                           // 0x38
};

struct Node_1409AE7B0
{
    Node_1409AE7B0* pNext;                  // 0x00
    Value_1409AE7B0* pValue;                // 0x08
};

struct Table_1409AE7B0
{
    char pad_000[0x1c8];
    unsigned long long nBucketCount;        // 0x1c8
    Node_1409AE7B0** ppBuckets;             // 0x1d0
};

struct Iterator_1409AE7B0
{
    Node_1409AE7B0* pNode;
    Node_1409AE7B0** ppBucket;
    Node_1409AE7B0** ppEnd;

    Iterator_1409AE7B0(Node_1409AE7B0** ppBegin, Node_1409AE7B0** ppEndIn)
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
// 0x00000001409AE7B0
void sub_00000001409AE7B0(void* pThis, Table_1409AE7B0* pTable, void* pOwner)
{
    if (!pTable->ppBuckets)
        return;
    for (Iterator_1409AE7B0 it(pTable->ppBuckets, pTable->ppBuckets + pTable->nBucketCount); it.pNode; it.Next())
        it.pNode->pValue->pOwner = pOwner;
}
