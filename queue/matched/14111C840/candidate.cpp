extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417E4498[];   // 0x00000001417E4498
extern void* g_00000001417BF9B0[];   // 0x00000001417BF9B0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_14111C840
{
    void MergeFrom(const Value_14111C840* pOther);   // 0x00000001412412E0

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
};

struct Bound_14111C840
{
    Value_14111C840 tValue;                      // 0x00
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pExtra;                           // 0x50
};

struct Callable_14111C840
{
    void** pVtbl;                           // 0x00
    Bound_14111C840 tBound;                      // 0x08
};

__forceinline void CopyBound_14111C840(Bound_14111C840* pTo, const Bound_14111C840* pFrom)
{
    Value_14111C840* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417E4498;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x000000014111C840
Callable_14111C840* sub_000000014111C840(const Callable_14111C840* pThis, Callable_14111C840* pWhere)
{
    const Bound_14111C840* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14111C840(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BF9B0;
    return pWhere;
}
