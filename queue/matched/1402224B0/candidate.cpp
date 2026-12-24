// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014163BE50[];   // 0x000000014163BE50

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001402224B0
Callable* sub_00000001402224B0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014163BE50;
    return pWhere;
}
