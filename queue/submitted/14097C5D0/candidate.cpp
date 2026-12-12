// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E630[];   // 0x000000014175E630

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014097C5D0
Callable* sub_000000014097C5D0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014175E630;
    return pWhere;
}
