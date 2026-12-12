// The virtual copy of a callable: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732C48[];   // 0x0000000141732C48

struct Callable_00000001403DFE70
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    short wField_10;
    char bField_12;
};

// 0x00000001403DFE70
Callable_00000001403DFE70* sub_00000001403DFE70(const Callable_00000001403DFE70* pThis, Callable_00000001403DFE70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pField_8 = pThis->pField_8;
    pWhere->wField_10 = pThis->wField_10;
    pWhere->bField_12 = pThis->bField_12;
    pWhere->pVtbl = g_0000000141732C48;
    return pWhere;
}
