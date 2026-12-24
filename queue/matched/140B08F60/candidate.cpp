struct D2Object140B08F40Strc
{
    char pad0x00[0x68];
    int nId;                            // 0x68
    char pad0x6C[0x1F0 - 0x6C];
    long long nValue;                   // 0x1F0
};

struct D2Search140B08F40Strc
{
    int nId;                            // 0x00
    D2Object140B08F40Strc* pFound;      // 0x08
};

int sub_0000000140B08F40(void* pUnused, D2Object140B08F40Strc* pObject, D2Search140B08F40Strc* pSearch);   // 0x0000000140B08F40

typedef int (*Visit_0000000140B08F60)(void* pUnused, D2Object140B08F40Strc* pObject, D2Search140B08F40Strc* pSearch);
void sub_0000000140B15770(void* pOwner, void* pList, D2Search140B08F40Strc* pSearch, Visit_0000000140B08F60 pfnVisit);   // 0x0000000140B15770

struct Owner_0000000140B08F60
{
    char pad0x00[0xD8];
    char* pPrimary;                     // 0xD8
    char* pOverride;                    // 0xE0
    char pad0xE8[0xCE0 - 0xE8];
    int nCachedId;                      // 0xCE0
};

// Looks up the object with the cached id and returns its value, forgetting the id when it is gone.
// 0x0000000140B08F60
long long sub_0000000140B08F60(Owner_0000000140B08F60* pOwner)
{
    if (pOwner->nCachedId != -1 && (pOwner->pOverride || pOwner->pPrimary))
    {
        D2Search140B08F40Strc search;
        search.nId = pOwner->nCachedId;
        search.pFound = nullptr;
        char* pSource = pOwner->pOverride ? pOwner->pOverride : pOwner->pPrimary;
        sub_0000000140B15770(pOwner, pSource + 0xE8, &search, sub_0000000140B08F40);
        if (!search.pFound)
            pOwner->nCachedId = -1;
        else
            return search.pFound->nValue;
    }
    return -1;
}
