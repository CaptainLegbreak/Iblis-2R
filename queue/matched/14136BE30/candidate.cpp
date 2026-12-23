extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FECE0[];   // 0x00000001417FECE0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14136BE30
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* p28;                           // 0x28
};

struct Callable_14136BE30
{
    void** pVtbl;                           // 0x00
    Bound_14136BE30 tBound;                      // 0x08
};

__forceinline void CopyBound_14136BE30(Bound_14136BE30* pTo, const Bound_14136BE30* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->p28 = pFrom->p28;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x000000014136BE30
Callable_14136BE30* sub_000000014136BE30(const Callable_14136BE30* pThis, Callable_14136BE30* pWhere)
{
    const Bound_14136BE30* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14136BE30(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417FECE0;
    return pWhere;
}
