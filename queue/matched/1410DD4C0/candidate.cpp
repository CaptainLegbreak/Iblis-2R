// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D9C88[];   // 0x00000001416D9C88

struct Callable_00000001410DD4C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    char bField_10;
    char aPad_11[7];
    void* pField_18;
};

// 0x00000001410DD4C0
Callable_00000001410DD4C0* sub_00000001410DD4C0(const Callable_00000001410DD4C0* pThis, Callable_00000001410DD4C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->bField_10 = pThis->bField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pVtbl = g_00000001416D9C88;
    return pWhere;
}
