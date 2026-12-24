// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141642640[];   // 0x0000000141642640

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014029BA80
Callable* sub_000000014029BA80(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141642640;
    return pWhere;
}
