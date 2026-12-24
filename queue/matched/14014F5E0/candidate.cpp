// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141631B18[];   // 0x0000000141631B18

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014014F5E0
Callable* sub_000000014014F5E0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141631B18;
    return pWhere;
}
