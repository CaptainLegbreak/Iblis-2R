// The virtual move of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713340[];   // 0x0000000141713340

struct Callable_00000001412F54D0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    void* pField_20;
};

// 0x00000001412F54D0
Callable_00000001412F54D0* sub_00000001412F54D0(Callable_00000001412F54D0* pThis, Callable_00000001412F54D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pThis->pField_18 = 0;
    pThis->pField_20 = 0;
    pWhere->pVtbl = g_0000000141713340;
    return pWhere;
}
