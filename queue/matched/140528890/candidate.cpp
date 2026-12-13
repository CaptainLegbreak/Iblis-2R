// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141738900[];   // 0x0000000141738900

struct Callable_0000000140528890
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    char bField_8;
};

// 0x0000000140528890
Callable_0000000140528890* sub_0000000140528890(const Callable_0000000140528890* pThis, Callable_0000000140528890* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bField_8 = pThis->bField_8;
    pWhere->pVtbl = g_0000000141738900;
    return pWhere;
}
