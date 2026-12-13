// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_00000001417187E8[];   // 0x00000001417187E8

struct Callable_0000000140087920
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x0000000140087920
Callable_0000000140087920* sub_0000000140087920(const Callable_0000000140087920* pThis, Callable_0000000140087920* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_00000001417187E8;
    return pWhere;
}
