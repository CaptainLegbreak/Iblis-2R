// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* gpRowFunctorVTable[];   // 0x000000014163DD00

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014025E7E0
Callable* sub_000000014025E7E0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = gpRowFunctorVTable;
    return pWhere;
}
