// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014163BF10[];   // 0x000000014163BF10

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140222B90
Callable* sub_0000000140222B90(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014163BF10;
    return pWhere;
}
