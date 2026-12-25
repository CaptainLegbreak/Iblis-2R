// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F3C8[];   // 0x000000014169F3C8

struct Callable_0000000140B95E70
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x0000000140B95E70
Callable_0000000140B95E70* sub_0000000140B95E70(const Callable_0000000140B95E70* pThis, Callable_0000000140B95E70* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014169F3C8;
    return pWhere;
}
