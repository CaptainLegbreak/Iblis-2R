// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417C53E0[];   // 0x00000001417C53E0

struct Callable_0000000141132FA0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    void* pField_10;
};

// 0x0000000141132FA0
Callable_0000000141132FA0* sub_0000000141132FA0(const Callable_0000000141132FA0* pThis, Callable_0000000141132FA0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->pField_10 = pThis->pField_10;
    pWhere->pVtbl = g_00000001417C53E0;
    return pWhere;
}
