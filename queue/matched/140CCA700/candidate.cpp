// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141796B28[];   // 0x0000000141796B28

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140CCA700
Callable* sub_0000000140CCA700(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141796B28;
    return pWhere;
}
