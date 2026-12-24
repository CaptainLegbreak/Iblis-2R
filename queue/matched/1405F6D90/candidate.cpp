struct Node_1405F6D90
{
    Node_1405F6D90* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_1405F5860
{
    unsigned long long nBuckets;       // 0x00
    Node_1405F6D90** ppBuckets;               // 0x08
};

struct Iterator_1405F6D90
{
    Node_1405F6D90* pNode;
    Node_1405F6D90** ppBucket;
    Node_1405F6D90** ppEnd;

    Iterator_1405F6D90(Map_1405F5860* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_1405F6D90*)0)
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
        if (pNode > (Node_1405F6D90*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_1405F5860* sub_00000001405F5860();   // 0x00000001405F5860

// Returns the name of the table entry with the given id, or an empty string.
// 0x00000001405F6D90
const char* sub_00000001405F6D90(void* pUnused, int nId)
{
    for (Iterator_1405F6D90 it(sub_00000001405F5860()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
