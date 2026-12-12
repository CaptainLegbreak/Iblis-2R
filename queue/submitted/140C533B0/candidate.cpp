// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178FCB8[];   // 0x000000014178FCB8

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140C533B0
Callable* sub_0000000140C533B0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014178FCB8;
    return pWhere;
}
