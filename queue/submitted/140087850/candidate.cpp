// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_0000000141718868[];   // 0x0000000141718868

struct Callable_0000000140087850
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x0000000140087850
Callable_0000000140087850* sub_0000000140087850(const Callable_0000000140087850* pThis, Callable_0000000140087850* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_0000000141718868;
    return pWhere;
}
