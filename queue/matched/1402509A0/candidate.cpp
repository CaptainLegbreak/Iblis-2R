// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141725E40[];   // 0x0000000141725E40

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001402509A0
Callable* sub_00000001402509A0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141725E40;
    return pWhere;
}
