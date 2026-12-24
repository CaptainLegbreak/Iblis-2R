// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711A80[];   // 0x0000000141711A80

struct Capture_1412DDB50
{
    void* pFirst;
    void* pSecond;
};

struct Callable_1412DDB50
{
    void** pVtbl;
    Capture_1412DDB50 tCapture;
};

// 0x00000001412DDB50
Callable_1412DDB50* sub_00000001412DDB50(const Callable_1412DDB50* pThis, Callable_1412DDB50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412DDB50* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_0000000141711A80;
    return pWhere;
}
