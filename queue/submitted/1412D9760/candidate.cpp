// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170DE70[];   // 0x000000014170DE70

struct Capture_1412D9760
{
    void* pFirst;
    void* pSecond;
};

struct Callable_1412D9760
{
    void** pVtbl;
    Capture_1412D9760 tCapture;
};

// 0x00000001412D9760
Callable_1412D9760* sub_00000001412D9760(const Callable_1412D9760* pThis, Callable_1412D9760* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412D9760* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014170DE70;
    return pWhere;
}
