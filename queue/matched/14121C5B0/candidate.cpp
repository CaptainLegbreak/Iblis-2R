// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417DFBE0[];   // 0x00000001417DFBE0

struct Callable_000000014121C5B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
};

// 0x000000014121C5B0
Callable_000000014121C5B0* sub_000000014121C5B0(const Callable_000000014121C5B0* pThis, Callable_000000014121C5B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pVtbl = g_00000001417DFBE0;
    return pWhere;
}
