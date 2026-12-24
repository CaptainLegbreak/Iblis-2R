extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F6EF0[];   // 0x00000001416F6EF0
extern void* g_00000001416D24C0[];   // 0x00000001416D24C0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141097E40
{
    void MergeFrom(const Value_141097E40* pOther);   // 0x00000001411BD840

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
};

struct Bound_141097E40
{
    Value_141097E40 tValue;                      // 0x00
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pExtra;                           // 0x50
};

struct Callable_141097E40
{
    void** pVtbl;                           // 0x00
    Bound_141097E40 tBound;                      // 0x08
};

__forceinline void CopyBound_141097E40(Bound_141097E40* pTo, const Bound_141097E40* pFrom)
{
    Value_141097E40* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F6EF0;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x0000000141097E40
Callable_141097E40* sub_0000000141097E40(const Callable_141097E40* pThis, Callable_141097E40* pWhere)
{
    const Bound_141097E40* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_141097E40(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D24C0;
    return pWhere;
}
