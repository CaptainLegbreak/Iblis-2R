unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90

static inline unsigned int HashName_1408F6500(const char* szText)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
        return sub_0000000140279320(szText + 1, (c ^ 0x811C9DC5) * 0x1000193);
    return 0x811C9DC5;
}

static inline unsigned int HashNameLower_1408F6500(const char* szText)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
    {
        unsigned char lower = (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
        return sub_00000001400C5D90(szText + 1, (lower ^ 0x811C9DC5) * 0x1000193);
    }
    return 0x811C9DC5;
}

struct Handler_1408F6500
{
    int (*pfnEvaluate)(void* pData, float fValue);
    char aRest[0x68 - 0x08];
};
extern Handler_1408F6500 g_00000001418DF1C0[];   // 0x00000001418DF1C0

void sub_0000000140DA6E90(int nId, void* pUnused1, void* pUnused2, void* pData, void* pUnused4, float fScale, int nResult, float fValue, void* pContext);   // 0x0000000140DA6E90

#pragma pack(push, 4)
struct Entry_1408F6500
{
    const char* szName;                 // 0x00
    char aPad08[0x04];
    int nId;                            // 0x0C
    char aData[0x08];                   // 0x10
    unsigned char* pType;               // 0x18
};

struct Group_1408F6500
{
    const char* szName;                 // 0x00
    int nEntries;                       // 0x08
    Entry_1408F6500* pEntries;          // 0x0C
};
#pragma pack(pop)

struct Set_1408F6500
{
    char aPad00[0x08];
    float fScale;                       // 0x08
    char aPad0C[0x14 - 0x0C];
    int nGroups;                        // 0x14
    Group_1408F6500** ppGroups;         // 0x18
};

// Finds the entry with this name and id in the group with this name and fires it; true when one fired.
// 0x00000001408F6500
bool sub_00000001408F6500(Set_1408F6500** ppSet, const unsigned int* pGroupHash, const unsigned int* pEntryHash, int nId, float fValue, void* pContext)
{
    bool bFound = false;
    if (*ppSet)
    {
        for (int i = 0; i < (*ppSet)->nGroups; ++i)
        {
            if (bFound)
                break;
            Group_1408F6500* pGroup = (*ppSet)->ppGroups[i];
            if (*pGroupHash != HashName_1408F6500(pGroup->szName))
                continue;
            for (int j = 0; j < pGroup->nEntries; ++j)
            {
                if (bFound)
                    break;
                Entry_1408F6500* pEntry = &pGroup->pEntries[j];
                if (*pEntryHash == HashNameLower_1408F6500(pEntry->szName) && pEntry->nId == nId)
                {
                    float fScale = (*ppSet)->fScale;
                    int nResult = g_00000001418DF1C0[*pEntry->pType].pfnEvaluate(pEntry->aData, fValue);
                    sub_0000000140DA6E90(pEntry->nId, nullptr, nullptr, pEntry->aData, nullptr, fScale, nResult, fValue, pContext);
                    bFound = true;
                }
            }
        }
    }
    return bFound;
}
