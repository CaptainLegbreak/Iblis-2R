// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA148[];   // 0x00000001417FA148

struct Callable_000000014134ED20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x000000014134ED20
Callable_000000014134ED20* sub_000000014134ED20(const Callable_000000014134ED20* pThis, Callable_000000014134ED20* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_00000001417FA148;
    return pWhere;
}
