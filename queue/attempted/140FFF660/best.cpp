extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Record_140FFF660
{
    unsigned int nId;   // 0x00
    int n04;
    int n08;
    int n0C;
    int n10;
};

struct Table_140FFF660
{
    char pad0[0x08];
    Record_140FFF660* pRecords;   // 0x08
    unsigned int nCount;          // 0x10
};

struct TableOwner_140FFF660
{
    char pad0[0x38];
    Table_140FFF660* pTable;      // 0x38
};

struct Source_140FFF660
{
    char pad0[0x78];
    Record_140FFF660* pRecords;   // 0x78
    unsigned int nCount;          // 0x80
};

struct SourceOwner_140FFF660
{
    char pad0[0x38];
    Source_140FFF660* pSource;    // 0x38
};

struct Root_140FFF660
{
    char pad0[0xB0];
    TableOwner_140FFF660* pOwner; // 0xB0
};

struct Context_140FFF660
{
    Root_140FFF660* pRoot;            // 0x00
    char pad8[0x08];
    SourceOwner_140FFF660* pSource;   // 0x10
};

// 0x0000000140FFF660
int sub_0000000140FFF660(unsigned int nIndex, Context_140FFF660* pContext)
{
    if (!pContext->pSource)
        return 0;
    int bMissing = 1;
    TableOwner_140FFF660* pOwner = pContext->pRoot->pOwner;
    if (pOwner)
    {
        Source_140FFF660* pSource = pContext->pSource->pSource;
        if (nIndex < pSource->nCount)
        {
            Table_140FFF660* pTable = pOwner->pTable;
            int nNone = g_0000000141C48F60;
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
