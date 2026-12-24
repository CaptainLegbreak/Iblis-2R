// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern const void* g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014162BDF0[];   // 0x000000014162BDF0

struct Callable_0000000140066AA0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x0000000140066AA0
Callable_0000000140066AA0* sub_0000000140066AA0(const Callable_0000000140066AA0* pThis, Callable_0000000140066AA0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_000000014162BDF0;
    return pWhere;
}
