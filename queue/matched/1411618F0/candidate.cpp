// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C72B8[];   // 0x00000001417C72B8

struct Callable_00000001411618F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    int nField_10;
    char aPad_14[4];
    void* pField_18;
};

// 0x00000001411618F0
Callable_00000001411618F0* sub_00000001411618F0(const Callable_00000001411618F0* pThis, Callable_00000001411618F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->nField_10 = pThis->nField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pVtbl = g_00000001417C72B8;
    return pWhere;
}
