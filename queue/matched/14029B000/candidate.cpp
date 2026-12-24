// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* gpMissileFunctorVTable[];   // 0x0000000141642568

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014029B000
Callable* sub_000000014029B000(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = gpMissileFunctorVTable;
    return pWhere;
}
