// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141717B88[];   // 0x0000000141717B88

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014006C730
Callable* sub_000000014006C730(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141717B88;
    return pWhere;
}
