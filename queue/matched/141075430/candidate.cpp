extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F4DA8[];   // 0x00000001416F4DA8
extern void* g_00000001416D07B8[];   // 0x00000001416D07B8

struct Value_1411A7F80
{
    void MergeFrom(const Value_1411A7F80* pOther);   // 0x00000001411A7F80

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_141075430
{
    Value_1411A7F80 tValue;                 // 0x00
    char unk0x18[0x28 - 0x18];
    void* pTail;                            // 0x28
};
struct Callable_141075430
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141075430 tBound;                 // 0x10
};

__forceinline void CopyBound_141075430(Bound_141075430* pTo, const Bound_141075430* pFrom)
{
    Value_1411A7F80* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001416F4DA8;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound held value and tail pointer.
// 0x0000000141075430
Callable_141075430* sub_0000000141075430(const Callable_141075430* pThis, Callable_141075430* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141075430(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D07B8;
    return pWhere;
}
