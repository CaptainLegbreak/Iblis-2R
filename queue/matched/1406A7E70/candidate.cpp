struct Node_1406A7E70
{
    Node_1406A7E70* pNext;                    // 0x00
    const char* pName;                 // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                           // 0x30
};

struct NameMap_140666760
{
    unsigned long long nBuckets;       // 0x00
    Node_1406A7E70** ppBuckets;               // 0x08
};

struct Iterator_1406A7E70
{
    Node_1406A7E70* pNode;
    Node_1406A7E70** ppBucket;
    Node_1406A7E70** ppEnd;

    Iterator_1406A7E70(NameMap_140666760* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            pNode = *ppBucket;
            if (pNode <= (Node_1406A7E70*)0)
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
        if (pNode > (Node_1406A7E70*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

NameMap_140666760* sub_0000000140694260();   // 0x0000000140694260
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Returns the name of the table entry with the given id, or an empty string.
// 0x00000001406A7E70
const char* sub_00000001406A7E70(void* pUnused, int nId)
{
    for (Iterator_1406A7E70 it(sub_0000000140694260()); it.pNode; it.Next())
    {
        if (it.pNode->nId == nId)
            return it.pNode->pName;
    }
    return g_00000001415F6C40;
}
