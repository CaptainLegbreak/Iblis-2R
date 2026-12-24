// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141642940[];   // 0x0000000141642940

struct Callable_00000001402A46A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x00000001402A46A0
Callable_00000001402A46A0* sub_00000001402A46A0(const Callable_00000001402A46A0* pThis, Callable_00000001402A46A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_0000000141642940;
    return pWhere;
}
