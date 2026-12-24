// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_0000000141631550[];   // 0x0000000141631550

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140140860
Callable* sub_0000000140140860(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141631550;
    return pWhere;
}
