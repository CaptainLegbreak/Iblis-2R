// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164E2E0[];   // 0x000000014164E2E0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014057EE10
Callable* sub_000000014057EE10(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014164E2E0;
    return pWhere;
}
