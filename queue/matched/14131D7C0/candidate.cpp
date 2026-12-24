// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141716140[];   // 0x0000000141716140

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014131D7C0
Callable* sub_000000014131D7C0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141716140;
    return pWhere;
}
