// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_0000000141717C18[];   // 0x0000000141717C18

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014006C960
Callable* sub_000000014006C960(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141717C18;
    return pWhere;
}
