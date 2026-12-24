// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713BA0[];   // 0x0000000141713BA0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001412F7B10
Callable* sub_00000001412F7B10(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141713BA0;
    return pWhere;
}
