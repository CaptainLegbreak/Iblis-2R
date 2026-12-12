// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014175A0F0[];   // 0x000000014175A0F0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408C0610
Callable* sub_00000001408C0610(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175A0F0;
    return pWhere;
}
