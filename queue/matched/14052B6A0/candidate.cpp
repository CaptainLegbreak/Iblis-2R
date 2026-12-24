// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164C708[];   // 0x000000014164C708

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014052B6A0
Callable* sub_000000014052B6A0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014164C708;
    return pWhere;
}
