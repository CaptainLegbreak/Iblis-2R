// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162DF40[];   // 0x000000014162DF40

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140097960
Callable* sub_0000000140097960(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014162DF40;
    return pWhere;
}
