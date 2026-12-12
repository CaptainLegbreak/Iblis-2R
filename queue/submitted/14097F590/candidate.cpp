// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175F550[];   // 0x000000014175F550

struct Callable_000000014097F590
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x000000014097F590
Callable_000000014097F590* sub_000000014097F590(const Callable_000000014097F590* pThis, Callable_000000014097F590* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_000000014175F550;
    return pWhere;
}
