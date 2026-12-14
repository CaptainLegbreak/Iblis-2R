extern int g_0000000141D38140;   // 0x0000000141D38140

struct Record_141083930
{
    unsigned int nId;   // 0x00
    int n04;
    int n08;
    int n0C;
    int n10;
};

struct Table_141083930
{
    char pad0[0x08];
    Record_141083930* pRecords;   // 0x08
    unsigned int nCount;          // 0x10
};

struct TableOwner_141083930
{
    char pad0[0x38];
    Table_141083930* pTable;      // 0x38
};

struct Source_141083930
{
    char pad0[0x78];
    Record_141083930* pRecords;   // 0x78
    unsigned int nCount;          // 0x80
};

struct SourceOwner_141083930
{
    char pad0[0x38];
    Source_141083930* pSource;    // 0x38
};

struct Root_141083930
{
    char pad0[0xB0];
    TableOwner_141083930* pOwner; // 0xB0
};

struct Context_141083930
{
    Root_141083930* pRoot;            // 0x00
    char pad8[0x08];
    SourceOwner_141083930* pSource;   // 0x10
};

// 0x0000000141083930
int sub_0000000141083930(unsigned int nIndex, Context_141083930* pContext)
{
    if (!pContext->pSource)
        return 0;
    int bMissing = 1;
    TableOwner_141083930* pOwner = pContext->pRoot->pOwner;
    if (pOwner)
    {
        Source_141083930* pSource = pContext->pSource->pSource;
        if (nIndex < pSource->nCount)
        {
            Table_141083930* pTable = pOwner->pTable;
            int nNone = g_0000000141D38140;
            int nFound = nNone;
            for (unsigned int i = 0; i < pTable->nCount; ++i)
            {
                if (pTable->pRecords[i].nId == pSource->pRecords[nIndex].nId)
                {
                    nFound = i;
                    break;
                }
            }
            bMissing = nFound == nNone;
        }
    }
    return bMissing - 1;
}
