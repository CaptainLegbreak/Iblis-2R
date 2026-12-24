// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164F050[];   // 0x000000014164F050

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001405A4F20
Callable* sub_00000001405A4F20(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014164F050;
    return pWhere;
}
