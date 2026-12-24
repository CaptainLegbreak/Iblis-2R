// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164CBB0[];   // 0x000000014164CBB0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001405523F0
Callable* sub_00000001405523F0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014164CBB0;
    return pWhere;
}
