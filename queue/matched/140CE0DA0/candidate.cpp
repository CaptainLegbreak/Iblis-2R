// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B5A00[];   // 0x00000001416B5A00

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140CE0DA0
Callable* sub_0000000140CE0DA0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001416B5A00;
    return pWhere;
}
