// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014172A238[];   // 0x000000014172A238

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001402A6970
Callable* sub_00000001402A6970(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014172A238;
    return pWhere;
}
