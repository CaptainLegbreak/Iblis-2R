// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141712298[];   // 0x0000000141712298

struct Capture_1412E3D70
{
    void* pFirst;
    void* pSecond;
};

struct Callable_1412E3D70
{
    void** pVtbl;
    Capture_1412E3D70 tCapture;
};

// 0x00000001412E3D70
Callable_1412E3D70* sub_00000001412E3D70(const Callable_1412E3D70* pThis, Callable_1412E3D70* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412E3D70* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_0000000141712298;
    return pWhere;
}
