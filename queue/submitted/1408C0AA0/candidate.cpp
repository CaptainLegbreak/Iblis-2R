// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141759A60[];   // 0x0000000141759A60

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408C0AA0
Callable* sub_00000001408C0AA0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141759A60;
    return pWhere;
}
