struct Node_1406A5070
{
    Node_1406A5070* pNext;                  // 0x00
    const char* szValue;                    // 0x08
    char pad0x10[0x30 - 0x10];
    int nKey;                               // 0x30
};

struct Table_1406A5070
{
    unsigned long long nBuckets;            // 0x00
    Node_1406A5070** ppBuckets;             // 0x08
};

struct Iterator_1406A5070
{
    Node_1406A5070* pNode;
    Node_1406A5070** ppBucket;
    Node_1406A5070** ppEnd;

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        while (!pNode && ++ppBucket < ppEnd)
            pNode = *ppBucket;
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
Table_1406A5070* sub_00000001404D63E0(void* pOwner);   // 0x00000001404D63E0

// 0x00000001406A5070
const char* sub_00000001406A5070(void* pOwner, int nKey)
{
    Table_1406A5070* pTable = sub_00000001404D63E0(pOwner);
    if (pTable->ppBuckets)
    {
        Node_1406A5070** ppBucket = pTable->ppBuckets;
        Node_1406A5070** ppEnd = pTable->ppBuckets + pTable->nBuckets;
        Node_1406A5070* pNode = *ppBucket;
        if (!pNode)
        {
            while (++ppBucket < ppEnd)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
            if (!pNode)
                return g_00000001415F6C40;
        }
        for (;;)
        {
            if (pNode->nKey == nKey)
                return pNode->szValue;
            if (pNode)
                pNode = pNode->pNext;
            if (!pNode)
            {
                while (++ppBucket < ppEnd)
                {
                    pNode = *ppBucket;
                    if (pNode)
                        break;
                }
                if (!pNode)
                    break;
            }
        }
    }
    return g_00000001415F6C40;
}
