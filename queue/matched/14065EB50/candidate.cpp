// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014165A708[];   // 0x000000014165A708

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014065EB50
Callable* sub_000000014065EB50(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014165A708;
    return pWhere;
}
