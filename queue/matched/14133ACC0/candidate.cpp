// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9000[];   // 0x00000001417F9000

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014133ACC0
Callable* sub_000000014133ACC0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417F9000;
    return pWhere;
}
