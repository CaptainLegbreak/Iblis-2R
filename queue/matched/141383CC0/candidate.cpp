// The virtual move of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FFDA8[];   // 0x00000001417FFDA8

struct Callable_0000000141383CC0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    void* pField_20;
};

// 0x0000000141383CC0
Callable_0000000141383CC0* sub_0000000141383CC0(Callable_0000000141383CC0* pThis, Callable_0000000141383CC0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pField_20 = pThis->pField_20;
    pThis->pField_18 = 0;
    pThis->pField_20 = 0;
    pWhere->pVtbl = g_00000001417FFDA8;
    return pWhere;
}
