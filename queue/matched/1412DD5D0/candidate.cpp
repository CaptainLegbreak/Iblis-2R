extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417118A0[];   // 0x00000001417118A0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_1412DD5D0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* p28;                           // 0x28
};

struct Callable_1412DD5D0
{
    void** pVtbl;                           // 0x00
    Bound_1412DD5D0 tBound;                      // 0x08
};

__forceinline void CopyBound_1412DD5D0(Bound_1412DD5D0* pTo, const Bound_1412DD5D0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->p28 = pFrom->p28;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x00000001412DD5D0
Callable_1412DD5D0* sub_00000001412DD5D0(const Callable_1412DD5D0* pThis, Callable_1412DD5D0* pWhere)
{
    const Bound_1412DD5D0* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1412DD5D0(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001417118A0;
    return pWhere;
}
