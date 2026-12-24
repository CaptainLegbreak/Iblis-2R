// The virtual move of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C1A0[];   // 0x000000014166C1A0

struct Callable_00000001407DB010
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    void* pField_20;
    void* pField_28;
    void* pField_30;
};

// 0x00000001407DB010
Callable_00000001407DB010* sub_00000001407DB010(Callable_00000001407DB010* pThis, Callable_00000001407DB010* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pThis->pField_8 = 0;
    pThis->pField_10 = 0;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pWhere->pField_28 = pThis->pField_28;
    pWhere->pField_30 = pThis->pField_30;
    pWhere->pVtbl = g_000000014166C1A0;
    return pWhere;
}
