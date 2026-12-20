// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C0268[];   // 0x00000001417C0268

struct Callable_000000014112EBA0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    short wField_10;
};

// 0x000000014112EBA0
Callable_000000014112EBA0* sub_000000014112EBA0(const Callable_000000014112EBA0* pThis, Callable_000000014112EBA0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->wField_10 = pThis->wField_10;
    pWhere->pVtbl = g_00000001417C0268;
    return pWhere;
}
