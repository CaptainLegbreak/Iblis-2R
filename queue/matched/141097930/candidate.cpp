extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1F40[];   // 0x00000001416D1F40

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_141097930
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    int n28;                           // 0x28
};

struct Callable_141097930
{
    void** pVtbl;                           // 0x00
    Bound_141097930 tBound;                      // 0x08
};

__forceinline void CopyBound_141097930(Bound_141097930* pTo, const Bound_141097930* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->n28 = pFrom->n28;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x0000000141097930
Callable_141097930* sub_0000000141097930(const Callable_141097930* pThis, Callable_141097930* pWhere)
{
    const Bound_141097930* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_141097930(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D1F40;
    return pWhere;
}
