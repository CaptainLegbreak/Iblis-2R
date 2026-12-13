// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178EF40[];   // 0x000000014178EF40

struct Callable_0000000140C396A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
};

// 0x0000000140C396A0
Callable_0000000140C396A0* sub_0000000140C396A0(const Callable_0000000140C396A0* pThis, Callable_0000000140C396A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pVtbl = g_000000014178EF40;
    return pWhere;
}
