// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2C70[];   // 0x00000001416D2C70

struct Callable_00000001410AA510
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    short wField_10;
};

// 0x00000001410AA510
Callable_00000001410AA510* sub_00000001410AA510(const Callable_00000001410AA510* pThis, Callable_00000001410AA510* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->wField_10 = pThis->wField_10;
    pWhere->pVtbl = g_00000001416D2C70;
    return pWhere;
}
