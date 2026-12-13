// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141801F28[];   // 0x0000000141801F28

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014138C290
Callable* sub_000000014138C290(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141801F28;
    return pWhere;
}
