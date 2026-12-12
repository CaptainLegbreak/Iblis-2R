// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141759C58[];   // 0x0000000141759C58

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408C0D90
Callable* sub_00000001408C0D90(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141759C58;
    return pWhere;
}
