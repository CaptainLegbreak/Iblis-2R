// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F87C0[];   // 0x00000001417F87C0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000141331E80
Callable* sub_0000000141331E80(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417F87C0;
    return pWhere;
}
