// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014173B308[];   // 0x000000014173B308

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001405FD400
Callable* sub_00000001405FD400(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014173B308;
    return pWhere;
}
