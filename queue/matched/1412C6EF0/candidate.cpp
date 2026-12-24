// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170CC60[];   // 0x000000014170CC60

struct Callable_00000001412C6EF0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x00000001412C6EF0
Callable_00000001412C6EF0* sub_00000001412C6EF0(const Callable_00000001412C6EF0* pThis, Callable_00000001412C6EF0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014170CC60;
    return pWhere;
}
