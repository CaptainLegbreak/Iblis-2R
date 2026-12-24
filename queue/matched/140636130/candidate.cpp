struct Node_140636130
{
    Node_140636130* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_1406276E0
{
    unsigned long long nBuckets;       // 0x00
    Node_140636130** ppBuckets;               // 0x08
};

struct Iterator_140636130
{
    Node_140636130* pNode;
    Node_140636130** ppBucket;
    Node_140636130** ppEnd;

    Iterator_140636130(Map_1406276E0* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_140636130*)0)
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
        if (pNode > (Node_140636130*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_1406276E0* sub_00000001406276E0();   // 0x00000001406276E0

// Returns the name of the table entry with the given id, or an empty string.
// 0x0000000140636130
const char* sub_0000000140636130(void* pUnused, int nId)
{
    for (Iterator_140636130 it(sub_00000001406276E0()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
