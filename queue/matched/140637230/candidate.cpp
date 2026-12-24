struct Node_140637230
{
    Node_140637230* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_140626330
{
    unsigned long long nBuckets;       // 0x00
    Node_140637230** ppBuckets;               // 0x08
};

struct Iterator_140637230
{
    Node_140637230* pNode;
    Node_140637230** ppBucket;
    Node_140637230** ppEnd;

    Iterator_140637230(Map_140626330* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_140637230*)0)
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
        if (pNode > (Node_140637230*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_140626330* sub_0000000140626330();   // 0x0000000140626330

// Returns the name of the table entry with the given id, or an empty string.
// 0x0000000140637230
const char* sub_0000000140637230(void* pUnused, int nId)
{
    for (Iterator_140637230 it(sub_0000000140626330()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
