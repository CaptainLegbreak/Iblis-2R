// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141666A18[];   // 0x0000000141666A18
extern void* g_0000000141666A30[];   // 0x0000000141666A30

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014074C480
Callable* sub_000000014074C480(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141666A18;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141666A30;
    return pWhere;
}
