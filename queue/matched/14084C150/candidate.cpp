// The virtual move of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759330[];   // 0x0000000141759330

struct Callable_000000014084C150
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    void* pField_20;
    void* pField_28;
    void* pField_30;
};

// 0x000000014084C150
Callable_000000014084C150* sub_000000014084C150(Callable_000000014084C150* pThis, Callable_000000014084C150* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pThis->pField_8 = 0;
    pThis->pField_10 = 0;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pWhere->pField_28 = pThis->pField_28;
    pWhere->pField_30 = pThis->pField_30;
    pWhere->pVtbl = g_0000000141759330;
    return pWhere;
}
