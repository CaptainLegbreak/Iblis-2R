extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417BF9E0[];   // 0x00000001417BF9E0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Value_1410F4EE0
{
    void MergeFrom(const Value_1410F4EE0* pOther);   // 0x0000000141175800

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

struct Bound_14111C0C0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    Value_1410F4EE0 tValue;                 // 0x28
    void* pExtra;                           // 0x48
};

struct Callable_14111C0C0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14111C0C0 tBound;                 // 0x10
};

__forceinline void CopyBound_14111C0C0(Bound_14111C0C0* pTo, const Bound_14111C0C0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    Value_1410F4EE0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417CBD98;
    pValue->pData = nullptr;
    pValue->nSize = 0;
    pValue->nCapacity = 0;
    pValue->nFlags = 0;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the bound value, tracked value and pointer.
// 0x000000014111C0C0
Callable_14111C0C0* sub_000000014111C0C0(const Callable_14111C0C0* pThis, Callable_14111C0C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_14111C0C0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BF9E0;
    return pWhere;
}
