extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA210[];   // 0x00000001417FA210

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14134ED40
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* p28;                           // 0x28
    void* p30;                           // 0x30
};

struct Callable_14134ED40
{
    void** pVtbl;                           // 0x00
    Bound_14134ED40 tBound;                      // 0x08
};

__forceinline void CopyBound_14134ED40(Bound_14134ED40* pTo, const Bound_14134ED40* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->p28 = pFrom->p28;
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x000000014134ED40
Callable_14134ED40* sub_000000014134ED40(const Callable_14134ED40* pThis, Callable_14134ED40* pWhere)
{
    const Bound_14134ED40* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14134ED40(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417FA210;
    return pWhere;
}
