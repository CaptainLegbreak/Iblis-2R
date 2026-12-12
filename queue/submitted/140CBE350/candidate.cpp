// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141795550[];   // 0x0000000141795550

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140CBE350
Callable* sub_0000000140CBE350(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141795550;
    return pWhere;
}
