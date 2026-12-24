struct Node_14015C400
{
    Node_14015C400* pNext;                    // 0x00
    int nValue;                        // 0x08
    int nId;                           // 0x0C
};

struct Map_14015C400
{
    unsigned long long nBuckets;       // 0x00
    Node_14015C400** ppBuckets;               // 0x08
};

struct Iterator_14015C400
{
    Node_14015C400* pNode;
    Node_14015C400** ppBucket;
    Node_14015C400** ppEnd;

    Iterator_14015C400(Map_14015C400* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            pNode = *ppBucket;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            if (pNode <= (Node_14015C400*)0)
                SkipEmpty();
        }
    }

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }

    void Next()
    {
        if (pNode > (Node_14015C400*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

extern Map_14015C400 g_00000001418FC798;   // 0x00000001418FC798
// iblis: differs the whole map; the other declarations name its first member, the bucket count

// Returns the value of the table entry with the given id, or -1.
// 0x000000014015C400
int sub_000000014015C400(int nId)
{
    for (Iterator_14015C400 it(&g_00000001418FC798); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->nValue;
    }
    return -1;
}
