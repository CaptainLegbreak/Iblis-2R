// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C7258[];   // 0x00000001417C7258

struct Callable_0000000141161940
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    char bField_10;
    char aPad_11[7];
    void* pField_18;
};

// 0x0000000141161940
Callable_0000000141161940* sub_0000000141161940(const Callable_0000000141161940* pThis, Callable_0000000141161940* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->bField_10 = pThis->bField_10;
    pWhere->pField_18 = pThis->pField_18;
    pWhere->pVtbl = g_00000001417C7258;
    return pWhere;
}
