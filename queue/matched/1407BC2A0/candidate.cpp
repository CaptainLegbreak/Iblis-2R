// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141753630[];   // 0x0000000141753630
extern void* g_00000001417535C8[];   // 0x00000001417535C8

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001407BC2A0
Callable* sub_00000001407BC2A0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141753630;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417535C8;
    return pWhere;
}
