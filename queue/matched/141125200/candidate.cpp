extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E8660[];   // 0x00000001417E8660
extern void* g_00000001417BFDD0[];   // 0x00000001417BFDD0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_141125200
{
    void MergeFrom(const Value_141125200* pOther);   // 0x0000000141260FD0

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_141125200
{
    Value_141125200 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
};

struct Callable_141125200
{
    void** pVtbl;                           // 0x00
    Bound_141125200 tBound;                      // 0x08
};

__forceinline void CopyBound_141125200(Bound_141125200* pTo, const Bound_141125200* pFrom)
{
    Value_141125200* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E8660;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
}

// Copies the callable into pWhere: the bound held value, the value.
// 0x0000000141125200
Callable_141125200* sub_0000000141125200(const Callable_141125200* pThis, Callable_141125200* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_141125200(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BFDD0;
    return pWhere;
}
