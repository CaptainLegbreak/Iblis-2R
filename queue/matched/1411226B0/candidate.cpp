extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417E7E80[];   // 0x00000001417E7E80
extern void* g_00000001417BFC78[];   // 0x00000001417BFC78

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1411226B0
{
    void MergeFrom(const Value_1411226B0* pOther);   // 0x000000014125A4E0

    const void* pVtable;                    // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

struct Bound_1411226B0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1411226B0 tValue;                 // 0x28
    char unk0x50[0x60 - 0x50];
    void* pExtra;                           // 0x60
};

struct Callable_1411226B0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1411226B0 tBound;                 // 0x10
};

__forceinline void CopyBound_1411226B0(Bound_1411226B0* pTo, const Bound_1411226B0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    Value_1411226B0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E7E80;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, held value and pointer.
// 0x00000001411226B0
Callable_1411226B0* sub_00000001411226B0(const Callable_1411226B0* pThis, Callable_1411226B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1411226B0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BFC78;
    return pWhere;
}
