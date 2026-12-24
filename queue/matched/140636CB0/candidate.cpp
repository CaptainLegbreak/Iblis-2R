struct Node_140636CB0
{
    Node_140636CB0* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct Map_140626A40
{
    unsigned long long nBuckets;       // 0x00
    Node_140636CB0** ppBuckets;               // 0x08
};

struct Iterator_140636CB0
{
    Node_140636CB0* pNode;
    Node_140636CB0** ppBucket;
    Node_140636CB0** ppEnd;

    Iterator_140636CB0(Map_140626A40* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_140636CB0*)0)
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
        if (pNode > (Node_140636CB0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

Map_140626A40* sub_0000000140626A40();   // 0x0000000140626A40

// Returns the name of the table entry with the given id, or an empty string.
// 0x0000000140636CB0
const char* sub_0000000140636CB0(void* pUnused, int nId)
{
    for (Iterator_140636CB0 it(sub_0000000140626A40()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return "";
}
