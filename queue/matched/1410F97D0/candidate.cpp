extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E2188[];   // 0x00000001417E2188
extern void* g_00000001417BDD68[];   // 0x00000001417BDD68

struct Value_14122C7F0
{
    void MergeFrom(const Value_14122C7F0* pOther);   // 0x000000014122C7F0

    void** pVtable;                         // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct Bound_1410F97D0
{
    Value_14122C7F0 tValue;                 // 0x00
    char unk0x18[0x28 - 0x18];
    void* pTail;                            // 0x28
};
struct Callable_1410F97D0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1410F97D0 tBound;                 // 0x10
};

__forceinline void CopyBound_1410F97D0(Bound_1410F97D0* pTo, const Bound_1410F97D0* pFrom)
{
    Value_14122C7F0* pValue = &pTo->tValue;
    pValue->pVtable = g_00000001417E2188;
    pValue->p08 = nullptr;
    pValue->p10 = nullptr;
    pValue->MergeFrom(&pFrom->tValue);
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound held value and tail pointer.
// 0x00000001410F97D0
Callable_1410F97D0* sub_00000001410F97D0(const Callable_1410F97D0* pThis, Callable_1410F97D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1410F97D0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417BDD68;
    return pWhere;
}
