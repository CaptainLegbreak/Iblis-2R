extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2120[];   // 0x00000001416D2120

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_141098040
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pFirst;                           // 0x28
    void* pSecond;                          // 0x30
};

struct Callable_141098040
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141098040 tBound;                 // 0x10
};

__forceinline void CopyBound_141098040(Bound_141098040* pTo, const Bound_141098040* pFrom)
{
    unsigned long long* pValue = &pTo->nValue;
    *pValue = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pValue, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pFirst = pFrom->pFirst;
    pTo->pSecond = pFrom->pSecond;
}

// Copies the callable into pWhere: the context, then the bound value and the two pointers.
// 0x0000000141098040
Callable_141098040* sub_0000000141098040(const Callable_141098040* pThis, Callable_141098040* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141098040(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2120;
    return pWhere;
}
