struct Node_140632BB0
{
    Node_140632BB0* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_140C397D0
{
    unsigned long long nBuckets;       // 0x00
    Node_140632BB0** ppBuckets;               // 0x08
};

struct Iterator_140632BB0
{
    Node_140632BB0* pNode;
    Node_140632BB0** ppBucket;
    Node_140632BB0** ppEnd;

    Iterator_140632BB0(Map_140C397D0* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_140632BB0*)0)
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
        if (pNode > (Node_140632BB0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_140C397D0* sub_0000000140C397D0();   // 0x0000000140C397D0

// Returns the name of the table entry with the given id, or an empty string.
// 0x0000000140632BB0
const char* sub_0000000140632BB0(void* pUnused, int nId)
{
    for (Iterator_140632BB0 it(sub_0000000140C397D0()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
