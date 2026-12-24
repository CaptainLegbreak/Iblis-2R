// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141672368[];   // 0x0000000141672368

struct Callable_000000014090C9F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x000000014090C9F0
Callable_000000014090C9F0* sub_000000014090C9F0(const Callable_000000014090C9F0* pThis, Callable_000000014090C9F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_0000000141672368;
    return pWhere;
}
