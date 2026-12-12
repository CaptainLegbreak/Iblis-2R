// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417281D8[];   // 0x00000001417281D8

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001402691D0
Callable* sub_00000001402691D0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417281D8;
    return pWhere;
}
