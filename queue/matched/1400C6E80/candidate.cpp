// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014171B158[];   // 0x000000014171B158

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001400C6E80
Callable* sub_00000001400C6E80(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014171B158;
    return pWhere;
}
