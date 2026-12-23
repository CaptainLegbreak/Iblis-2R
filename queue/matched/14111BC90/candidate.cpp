extern void* g_0000000141717548[];   // 0x0000000141717548
extern const char g_00000001417E4070[];   // 0x00000001417E4070
extern void* g_00000001417BF3D0[];   // 0x00000001417BF3D0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_14111BC90
{
    void MergeFrom(const Value_14111BC90* pOther);   // 0x0000000141242970

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
};

struct Bound_14111BC90
{
    Value_14111BC90 tValue;                      // 0x00
    unsigned long long nValue;              // 0x20
    char unk0x28[0x48 - 0x28];
    void* pExtra;                           // 0x48
};

struct Callable_14111BC90
{
    void** pVtbl;                           // 0x00
    Bound_14111BC90 tBound;                      // 0x08
};

__forceinline void CopyBound_14111BC90(Bound_14111BC90* pTo, const Bound_14111BC90* pFrom)
{
    Value_14111BC90* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001417E4070;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x000000014111BC90
Callable_14111BC90* sub_000000014111BC90(const Callable_14111BC90* pThis, Callable_14111BC90* pWhere)
{
    const Bound_14111BC90* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14111BC90(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BF3D0;
    return pWhere;
}
