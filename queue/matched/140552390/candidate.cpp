// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164CD70[];   // 0x000000014164CD70

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140552390
Callable* sub_0000000140552390(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014164CD70;
    return pWhere;
}
