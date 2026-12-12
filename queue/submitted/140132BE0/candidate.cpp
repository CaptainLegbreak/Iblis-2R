// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014171C840[];   // 0x000000014171C840

struct Callable_0000000140132BE0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x0000000140132BE0
Callable_0000000140132BE0* sub_0000000140132BE0(const Callable_0000000140132BE0* pThis, Callable_0000000140132BE0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014171C840;
    return pWhere;
}
