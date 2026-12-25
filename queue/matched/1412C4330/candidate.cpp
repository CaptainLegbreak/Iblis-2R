// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C878[];   // 0x000000014170C878

struct Capture_1412C4330
{
    void* pFirst;
    void* pSecond;
};

struct Callable_1412C4330
{
    void** pVtbl;
    Capture_1412C4330 tCapture;
};

// 0x00000001412C4330
Callable_1412C4330* sub_00000001412C4330(const Callable_1412C4330* pThis, Callable_1412C4330* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412C4330* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014170C878;
    return pWhere;
}
