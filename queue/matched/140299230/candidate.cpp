// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141641ED0[];   // 0x0000000141641ED0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140299230
Callable* sub_0000000140299230(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141641ED0;
    return pWhere;
}
