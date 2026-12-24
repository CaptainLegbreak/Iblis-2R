// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170DE40[];   // 0x000000014170DE40

struct Capture_1412D9860
{
    void* pFirst;
    void* pSecond;
};

struct Callable_1412D9860
{
    void** pVtbl;
    Capture_1412D9860 tCapture;
};

// 0x00000001412D9860
Callable_1412D9860* sub_00000001412D9860(const Callable_1412D9860* pThis, Callable_1412D9860* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412D9860* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014170DE40;
    return pWhere;
}
