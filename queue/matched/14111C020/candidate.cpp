extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF550[];   // 0x00000001417BF550

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14111C020
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    int n28;                           // 0x28
};

struct Callable_14111C020
{
    void** pVtbl;                           // 0x00
    Bound_14111C020 tBound;                      // 0x08
};

__forceinline void CopyBound_14111C020(Bound_14111C020* pTo, const Bound_14111C020* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->n28 = pFrom->n28;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x000000014111C020
Callable_14111C020* sub_000000014111C020(const Callable_14111C020* pThis, Callable_14111C020* pWhere)
{
    const Bound_14111C020* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14111C020(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417BF550;
    return pWhere;
}
