// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733E20[];   // 0x0000000141733E20

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140442A70
Callable* sub_0000000140442A70(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141733E20;
    return pWhere;
}
