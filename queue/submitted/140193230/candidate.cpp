struct Node_140193230
{
    Node_140193230* pNext;                    // 0x00
    int nValue;                        // 0x08
    int nId;                           // 0x0C
};

struct Map_140193230
{
    unsigned long long nBuckets;       // 0x00
    Node_140193230** ppBuckets;               // 0x08
};

struct Iterator_140193230
{
    Node_140193230* pNode;
    Node_140193230** ppBucket;
    Node_140193230** ppEnd;

    Iterator_140193230(Map_140193230* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            pNode = *ppBucket;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            if (pNode <= (Node_140193230*)0)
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
        if (pNode > (Node_140193230*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

extern Map_140193230 g_00000001419EB808;   // 0x00000001419EB808
// iblis: differs the whole map; the other declarations name its first member, the bucket count

// Returns the value of the table entry with the given id, or -1.
// 0x0000000140193230
int sub_0000000140193230(int nId)
{
    for (Iterator_140193230 it(&g_00000001419EB808); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->nValue;
    }
    return -1;
}
