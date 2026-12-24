// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A1288[];   // 0x00000001416A1288

struct Callable_0000000140BB71F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
};

// 0x0000000140BB71F0
Callable_0000000140BB71F0* sub_0000000140BB71F0(const Callable_0000000140BB71F0* pThis, Callable_0000000140BB71F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pVtbl = g_00000001416A1288;
    return pWhere;
}
