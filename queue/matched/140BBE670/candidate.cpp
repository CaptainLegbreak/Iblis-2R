// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A19E8[];   // 0x00000001416A19E8

struct Callable_0000000140BBE670
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
};

// 0x0000000140BBE670
Callable_0000000140BBE670* sub_0000000140BBE670(const Callable_0000000140BBE670* pThis, Callable_0000000140BBE670* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pVtbl = g_00000001416A19E8;
    return pWhere;
}
