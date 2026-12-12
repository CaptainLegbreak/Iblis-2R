// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_0000000141734B78[];   // 0x0000000141734B78

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001404C5D30
Callable* sub_00000001404C5D30(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141734B78;
    return pWhere;
}
