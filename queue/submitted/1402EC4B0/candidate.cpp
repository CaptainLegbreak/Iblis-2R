// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014172EE08[];   // 0x000000014172EE08

struct Callable_00000001402EC4B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x00000001402EC4B0
Callable_00000001402EC4B0* sub_00000001402EC4B0(const Callable_00000001402EC4B0* pThis, Callable_00000001402EC4B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_000000014172EE08;
    return pWhere;
}
