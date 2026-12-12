// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175D498[];   // 0x000000014175D498

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014094B4B0
Callable* sub_000000014094B4B0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175D498;
    return pWhere;
}
