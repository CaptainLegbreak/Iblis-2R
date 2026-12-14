struct D2Object140B82EB0Strc
{
    char pad0x00[0x68];
    int nId;                            // 0x68
    char pad0x6C[0x1F0 - 0x6C];
    long long nValue;                   // 0x1F0
};

struct D2Search140B82EB0Strc
{
    int nId;                            // 0x00
    D2Object140B82EB0Strc* pFound;      // 0x08
};

int sub_0000000140B82EB0(void* pUnused, D2Object140B82EB0Strc* pObject, D2Search140B82EB0Strc* pSearch);   // 0x0000000140B82EB0

typedef int (*Visit_0000000140B82ED0)(void* pUnused, D2Object140B82EB0Strc* pObject, D2Search140B82EB0Strc* pSearch);
void sub_0000000140B8F6E0(void* pOwner, void* pList, D2Search140B82EB0Strc* pSearch, Visit_0000000140B82ED0 pfnVisit);   // 0x0000000140B8F6E0

struct Owner_0000000140B82ED0
{
    char pad0x00[0xD8];
    char* pPrimary;                     // 0xD8
    char* pOverride;                    // 0xE0
    char pad0xE8[0xCE0 - 0xE8];
    int nCachedId;                      // 0xCE0
};

// Looks up the object with the cached id and returns its value, forgetting the id when it is gone.
// 0x0000000140B82ED0
long long sub_0000000140B82ED0(Owner_0000000140B82ED0* pOwner)
{
    if (pOwner->nCachedId != -1 && (pOwner->pOverride || pOwner->pPrimary))
    {
        D2Search140B82EB0Strc search;
        search.nId = pOwner->nCachedId;
        search.pFound = nullptr;
        char* pSource = pOwner->pOverride ? pOwner->pOverride : pOwner->pPrimary;
        sub_0000000140B8F6E0(pOwner, pSource + 0xE8, &search, sub_0000000140B82EB0);
        if (!search.pFound)
            pOwner->nCachedId = -1;
        else
            return search.pFound->nValue;
    }
    return -1;
}
