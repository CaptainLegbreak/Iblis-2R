extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416F6D28[];   // 0x00000001416F6D28
extern void* g_00000001416D2430[];   // 0x00000001416D2430

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Value_141098110
{
    void MergeFrom(const Value_141098110* pOther);   // 0x00000001411BC940

    void** pVtable;
    void* p08;
    void* p10;
    void* p18;
    void* p20;
};

struct Bound_141098110
{
    Value_141098110 tValue;                      // 0x00
    unsigned long long nValue;              // 0x28
    char unk0x30[0x50 - 0x30];
    void* pExtra;                           // 0x50
};

struct Callable_141098110
{
    void** pVtbl;                           // 0x00
    Bound_141098110 tBound;                      // 0x08
};

__forceinline void CopyBound_141098110(Bound_141098110* pTo, const Bound_141098110* pFrom)
{
    Value_141098110* pValue = &pTo->tValue;
    pValue->pVtable = (void**)g_00000001416F6D28;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->p18 = nullptr;
    pValue->p20 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the bound held value, the value and the pointer.
// 0x0000000141098110
Callable_141098110* sub_0000000141098110(const Callable_141098110* pThis, Callable_141098110* pWhere)
{
    const Bound_141098110* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_141098110(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_00000001416D2430;
    return pWhere;
}
