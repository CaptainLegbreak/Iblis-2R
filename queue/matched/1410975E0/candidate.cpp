extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416F6998[];   // 0x00000001416F6998
extern void* g_00000001416D1CA0[];   // 0x00000001416D1CA0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_1410975E0
{
    void MergeFrom(const Value_1410975E0* pOther);   // 0x00000001411BDFD0

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_1410975E0
{
    Value_1410975E0 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pExtra;                           // 0x48
};

struct Callable_1410975E0
{
    void** pVtbl;                           // 0x00
    Bound_1410975E0 tBound;                      // 0x08
};

__forceinline void CopyBound_1410975E0(Bound_1410975E0* pTo, const Bound_1410975E0* pFrom)
{
    Value_1410975E0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416F6998;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x00000001410975E0
Callable_1410975E0* sub_00000001410975E0(const Callable_1410975E0* pThis, Callable_1410975E0* pWhere)
{
    const Bound_1410975E0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1410975E0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D1CA0;
    return pWhere;
}
