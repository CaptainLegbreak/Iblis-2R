// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern const void* g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014162BCA0[];   // 0x000000014162BCA0

struct Callable_00000001400669F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x00000001400669F0
Callable_00000001400669F0* sub_00000001400669F0(const Callable_00000001400669F0* pThis, Callable_00000001400669F0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_000000014162BCA0;
    return pWhere;
}
