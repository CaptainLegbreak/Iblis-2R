unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590

static inline unsigned int HashName_1409691D0(const char* szText)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
        return sub_00000001402C2400(szText + 1, (c ^ 0x811C9DC5) * 0x1000193);
    return 0x811C9DC5;
}

static inline unsigned int HashNameLower_1409691D0(const char* szText)
{
    unsigned char c = (unsigned char)szText[0];
    if (c)
    {
        unsigned char lower = (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
        return sub_00000001400DD590(szText + 1, (lower ^ 0x811C9DC5) * 0x1000193);
    }
    return 0x811C9DC5;
}

struct Handler_1409691D0
{
    int (*pfnEvaluate)(void* pData, float fValue);
    char aRest[0x68 - 0x08];
};
extern Handler_1409691D0 g_00000001419CE1A0[];   // 0x00000001419CE1A0

void sub_0000000140E2B160(int nId, void* pUnused1, void* pUnused2, void* pData, void* pUnused4, float fScale, int nResult, float fValue, void* pContext);   // 0x0000000140E2B160

#pragma pack(push, 4)
struct Entry_1409691D0
{
    const char* szName;                 // 0x00
    char aPad08[0x04];
    int nId;                            // 0x0C
    char aData[0x08];                   // 0x10
    unsigned char* pType;               // 0x18
};

struct Group_1409691D0
{
    const char* szName;                 // 0x00
    int nEntries;                       // 0x08
    Entry_1409691D0* pEntries;          // 0x0C
};
#pragma pack(pop)

struct Set_1409691D0
{
    char aPad00[0x08];
    float fScale;                       // 0x08
    char aPad0C[0x14 - 0x0C];
    int nGroups;                        // 0x14
    Group_1409691D0** ppGroups;         // 0x18
};

// Finds the entry with this name and id in the group with this name and fires it; true when one fired.
// 0x00000001409691D0
bool sub_00000001409691D0(Set_1409691D0** ppSet, const unsigned int* pGroupHash, const unsigned int* pEntryHash, int nId, float fValue, void* pContext)
{
    bool bFound = false;
    if (*ppSet)
    {
        for (int i = 0; i < (*ppSet)->nGroups; ++i)
        {
            if (bFound)
                break;
            Group_1409691D0* pGroup = (*ppSet)->ppGroups[i];
            if (*pGroupHash != HashName_1409691D0(pGroup->szName))
                continue;
            for (int j = 0; j < pGroup->nEntries; ++j)
            {
                if (bFound)
                    break;
                Entry_1409691D0* pEntry = &pGroup->pEntries[j];
                if (*pEntryHash == HashNameLower_1409691D0(pEntry->szName) && pEntry->nId == nId)
                {
                    float fScale = (*ppSet)->fScale;
                    int nResult = g_00000001419CE1A0[*pEntry->pType].pfnEvaluate(pEntry->aData, fValue);
                    sub_0000000140E2B160(pEntry->nId, nullptr, nullptr, pEntry->aData, nullptr, fScale, nResult, fValue, pContext);
                    bFound = true;
                }
            }
        }
    }
    return bFound;
}
