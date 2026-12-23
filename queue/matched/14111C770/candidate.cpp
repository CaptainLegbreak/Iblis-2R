extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF950[];   // 0x00000001417BF950

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14111C770
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pFirst;                           // 0x28
    void* pSecond;                          // 0x30
};

struct Callable_14111C770
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_14111C770 tBound;                 // 0x10
};

__forceinline void CopyBound_14111C770(Bound_14111C770* pTo, const Bound_14111C770* pFrom)
{
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_00000001400781C0((Storage_1400781C0*)pValue, (Storage_1400781C0*)&pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Copies the callable into pWhere: the context, then the bound value and the two pointers.
// 0x000000014111C770
Callable_14111C770* sub_000000014111C770(const Callable_14111C770* pThis, Callable_14111C770* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_14111C770(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BF950;
    return pWhere;
}
