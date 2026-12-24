// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D9C58[];   // 0x00000001416D9C58

struct Callable_00000001410DD470
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    int nField_10;
    char aPad_14[4];
    void* pField_18;
};

// 0x00000001410DD470
Callable_00000001410DD470* sub_00000001410DD470(const Callable_00000001410DD470* pThis, Callable_00000001410DD470* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->nField_10 = pThis->nField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pVtbl = g_00000001416D9C58;
    return pWhere;
}
