// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141647440[];   // 0x0000000141647440

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001403F7420
Callable* sub_00000001403F7420(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141647440;
    return pWhere;
}
