// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175A0C0[];   // 0x000000014175A0C0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001408C6190
Callable* sub_00000001408C6190(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175A0C0;
    return pWhere;
}
