extern "C" unsigned long long __cdecl strlen(const char* psz);
extern "C" int __cdecl memcmp(const void* p1, const void* p2, unsigned long long n);
#pragma intrinsic(strlen, memcmp)

struct Field_141042140
{
    char pad00[0x30];
    const char* pszName;                    // 0x30
};

struct Registry_141042140
{
    char pad00[0x1C];
    int nFirstId;                           // 0x1C
    Field_141042140** ppFields;             // 0x20
    unsigned int nFields;                   // 0x28
};

extern Registry_141042140* g_0000000141E0F1E0;   // 0x0000000141E0F1E0
extern int g_0000000141D38140;   // 0x0000000141D38140 (the index used when a name is not registered)
extern int g_0000000141F71A00;   // 0x0000000141F71A00

inline int FindField_141042140(Registry_141042140* pRegistry, const char* pszName)
{
    for (unsigned int i = 0; i < pRegistry->nFields; ++i)
    {
        const char* pszField = pRegistry->ppFields[i]->pszName;
        if (pszField && (int)strlen(pszField) == 11 && memcmp(pszName, pszField, 11) == 0)
            return i;
    }
    return g_0000000141D38140;
}

// The id of the "FloatValues" field, looked up once.
// 0x0000000141042140
int sub_0000000141042140()
{
    static int s_nId = g_0000000141E0F1E0->nFirstId + FindField_141042140(g_0000000141E0F1E0, "FloatValues");
    return s_nId;
}
