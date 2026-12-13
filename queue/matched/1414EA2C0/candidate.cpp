// The virtual move of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014181D708[];   // 0x000000014181D708

struct Callable_00000001414EA2C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
    void* pField_18;
    char aPad_20[8];
    void* pField_28;
};

// 0x00000001414EA2C0
Callable_00000001414EA2C0* sub_00000001414EA2C0(Callable_00000001414EA2C0* pThis, Callable_00000001414EA2C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pField_18 = pThis->pField_18;
    pThis->pField_10 = 0;
    pThis->pField_18 = 0;
    pWhere->pField_28 = pThis->pField_28;
    pWhere->pVtbl = g_000000014181D708;
    return pWhere;
}
