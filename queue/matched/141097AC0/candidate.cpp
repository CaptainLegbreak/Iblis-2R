extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416F6738[];   // 0x00000001416F6738
extern void* g_00000001416D22D0[];   // 0x00000001416D22D0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141097AC0
{
    void MergeFrom(const Value_141097AC0* pOther);   // 0x00000001411BCD30

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_141097AC0
{
    Value_141097AC0 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pExtra;                           // 0x48
};

struct Callable_141097AC0
{
    void** pVtbl;                           // 0x00
    Bound_141097AC0 tBound;                      // 0x08
};

__forceinline void CopyBound_141097AC0(Bound_141097AC0* pTo, const Bound_141097AC0* pFrom)
{
    Value_141097AC0* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416F6738;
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
// 0x0000000141097AC0
Callable_141097AC0* sub_0000000141097AC0(const Callable_141097AC0* pThis, Callable_141097AC0* pWhere)
{
    const Bound_141097AC0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_141097AC0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D22D0;
    return pWhere;
}
