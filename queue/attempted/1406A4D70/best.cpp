struct Node_1406A4D70
{
    Node_1406A4D70* pNext;                  // 0x00
    const char* szValue;                    // 0x08
    char pad0x10[0x30 - 0x10];
    int nKey;                               // 0x30
};

struct Table_1406A4D70
{
    unsigned long long nBuckets;            // 0x00
    Node_1406A4D70** ppBuckets;             // 0x08
};

struct Iterator_1406A4D70
{
    Node_1406A4D70* pNode;
    Node_1406A4D70** ppBucket;
    Node_1406A4D70** ppEnd;

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
Table_1406A4D70* sub_000000014066FD20(void* pOwner);   // 0x000000014066FD20

// 0x00000001406A4D70
const char* sub_00000001406A4D70(void* pOwner, int nKey)
{
    Table_1406A4D70* pTable = sub_000000014066FD20(pOwner);
    if (pTable->ppBuckets)
    {
        Iterator_1406A4D70 it;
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
