// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164BCF0[];   // 0x000000014164BCF0

struct Callable_00000001404B9FB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x00000001404B9FB0
Callable_00000001404B9FB0* sub_00000001404B9FB0(const Callable_00000001404B9FB0* pThis, Callable_00000001404B9FB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_000000014164BCF0;
    return pWhere;
}
