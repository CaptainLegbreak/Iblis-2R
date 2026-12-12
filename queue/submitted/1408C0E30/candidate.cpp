// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141759D48[];   // 0x0000000141759D48

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408C0E30
Callable* sub_00000001408C0E30(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141759D48;
    return pWhere;
}
