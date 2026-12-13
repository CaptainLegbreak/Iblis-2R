struct Table_14124D550
{
    void* pData;
    unsigned long long nCount;
};

struct Lookup_14124D550
{
    Table_14124D550* pTable;
};

struct Source_14124D550
{
    void* pUnknown00;
    Lookup_14124D550 tLookup;           // 0x08
    void* pUnknown10;
    union
    {
        int nId;
        void* pKey;
    };                                  // 0x18
    int nKind;                          // 0x20
};

void* sub_0000000140719C70(int nKind, int nId);   // 0x0000000140719C70
void* sub_000000014118E0E0(int nKind, void* pKey);   // 0x000000014118E0E0
void* sub_0000000140A6CCA0(Lookup_14124D550* pLookup, void* pValue);   // 0x0000000140A6CCA0

// 0x000000014124D550
void* sub_000000014124D550(Source_14124D550* pSource, void* pValue)
{
    if (pSource->nKind == 1)
        pValue = sub_0000000140719C70(pSource->nKind, pSource->nId);
    if (pSource->nKind == 2)
        pValue = sub_000000014118E0E0(pSource->nKind, pSource->pKey);
    if (pSource->tLookup.pTable && pSource->tLookup.pTable->nCount)
        return sub_0000000140A6CCA0(&pSource->tLookup, pValue);
    return pValue;
}
