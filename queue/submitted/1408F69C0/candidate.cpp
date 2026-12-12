// The virtual move of a one-pointer callable: base vtable, captured value taken over, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175BE58[];   // 0x000000014175BE58

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408F69C0
Callable* sub_00000001408F69C0(Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pThis->pCapture = 0;
    pWhere->pVtbl = g_000000014175BE58;
    return pWhere;
}
