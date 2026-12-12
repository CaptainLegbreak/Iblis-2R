// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175E6C0[];   // 0x000000014175E6C0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140979E10
Callable* sub_0000000140979E10(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175E6C0;
    return pWhere;
}
