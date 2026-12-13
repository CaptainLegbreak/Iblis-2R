// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_0000000141718788[];   // 0x0000000141718788

struct Callable_00000001400875F0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
};

// 0x00000001400875F0
Callable_00000001400875F0* sub_00000001400875F0(const Callable_00000001400875F0* pThis, Callable_00000001400875F0* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pVtbl = g_0000000141718788;
    return pWhere;
}
