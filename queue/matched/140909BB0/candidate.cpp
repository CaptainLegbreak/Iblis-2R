// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141672200[];   // 0x0000000141672200

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140909BB0
Callable* sub_0000000140909BB0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141672200;
    return pWhere;
}
