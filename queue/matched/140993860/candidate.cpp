// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175FB28[];   // 0x000000014175FB28

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140993860
Callable* sub_0000000140993860(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175FB28;
    return pWhere;
}
