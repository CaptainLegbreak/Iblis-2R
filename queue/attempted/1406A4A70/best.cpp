struct Node_1406A4A70
{
    Node_1406A4A70* pNext;                  // 0x00
    const char* szValue;                    // 0x08
    char pad0x10[0x30 - 0x10];
    int nKey;                               // 0x30
};

struct Table_1406A4A70
{
    unsigned long long nBuckets;            // 0x00
    Node_1406A4A70** ppBuckets;             // 0x08
};

struct Iterator_1406A4A70
{
    Node_1406A4A70* pNode;
    Node_1406A4A70** ppBucket;
    Node_1406A4A70** ppEnd;

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
Table_1406A4A70* sub_0000000140668F70(void* pOwner);   // 0x0000000140668F70

// 0x00000001406A4A70
const char* sub_00000001406A4A70(void* pOwner, int nKey)
{
    Table_1406A4A70* pTable = sub_0000000140668F70(pOwner);
    if (pTable->ppBuckets)
    {
        Iterator_1406A4A70 it;
        it.ppBucket = pTable->ppBuckets;
        it.ppEnd = pTable->ppBuckets + pTable->nBuckets;
        it.pNode = *it.ppBucket;
        if (!it.pNode)
        {
            while (++it.ppBucket < it.ppEnd)
            {
                it.pNode = *it.ppBucket;
                if (it.pNode)
                    break;
            }
        }
        for (; it.pNode; it.Advance())
        {
            if (it.pNode->nKey == nKey)
                return it.pNode->szValue;
        }
    }
    return g_00000001415F6C40;
}
