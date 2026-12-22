struct Node_1406A5070
{
    Node_1406A5070* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct NameMap_140666760
{
    unsigned long long nBuckets;       // 0x00
    Node_1406A5070** ppBuckets;               // 0x08
};

struct Iterator_1406A5070
{
    Node_1406A5070* pNode;
    Node_1406A5070** ppBucket;
    Node_1406A5070** ppEnd;

    Iterator_1406A5070(NameMap_140666760* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_1406A5070*)0)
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
        if (pNode > (Node_1406A5070*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

NameMap_140666760* sub_00000001404D63E0();   // 0x00000001404D63E0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Returns the name of the table entry with the given id, or an empty string.
// 0x00000001406A5070
const char* sub_00000001406A5070(void* pUnused, int nId)
{
    for (Iterator_1406A5070 it(sub_00000001404D63E0()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return g_00000001415F6C40;
}
