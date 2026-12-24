extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170CC00[];   // 0x000000014170CC00

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_1412C6F10
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* p28;                           // 0x28
    void* p30;                           // 0x30
};

struct Callable_1412C6F10
{
    void** pVtbl;                           // 0x00
    Bound_1412C6F10 tBound;                      // 0x08
};

__forceinline void CopyBound_1412C6F10(Bound_1412C6F10* pTo, const Bound_1412C6F10* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->p28 = pFrom->p28;
    pTo->p30 = pFrom->p30;
}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x00000001412C6F10
Callable_1412C6F10* sub_00000001412C6F10(const Callable_1412C6F10* pThis, Callable_1412C6F10* pWhere)
{
    const Bound_1412C6F10* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_1412C6F10(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_000000014170CC00;
    return pWhere;
}
