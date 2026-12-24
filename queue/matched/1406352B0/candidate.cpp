struct Node_1406352B0
{
    Node_1406352B0* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_1405F9630
{
    unsigned long long nBuckets;       // 0x00
    Node_1406352B0** ppBuckets;               // 0x08
};

struct Iterator_1406352B0
{
    Node_1406352B0* pNode;
    Node_1406352B0** ppBucket;
    Node_1406352B0** ppEnd;

    Iterator_1406352B0(Map_1405F9630* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_1406352B0*)0)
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
        if (pNode > (Node_1406352B0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_1405F9630* sub_00000001405F9630();   // 0x00000001405F9630

// Returns the name of the table entry with the given id, or an empty string.
// 0x00000001406352B0
const char* sub_00000001406352B0(void* pUnused, int nId)
{
    for (Iterator_1406352B0 it(sub_00000001405F9630()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
