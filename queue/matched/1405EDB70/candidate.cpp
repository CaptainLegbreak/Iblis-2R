// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014173AF20[];   // 0x000000014173AF20

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001405EDB70
Callable* sub_00000001405EDB70(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014173AF20;
    return pWhere;
}
