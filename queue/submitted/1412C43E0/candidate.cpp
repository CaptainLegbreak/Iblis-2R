// The virtual copy of a callable with a three-word capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C8F8[];   // 0x000000014170C8F8

struct Capture_1412C43E0
{
    void* pFirst;
    void* pSecond;
    void* pThird;
};

struct Callable_1412C43E0
{
    void** pVtbl;
    Capture_1412C43E0 tCapture;
};

// 0x00000001412C43E0
Callable_1412C43E0* sub_00000001412C43E0(const Callable_1412C43E0* pThis, Callable_1412C43E0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_1412C43E0* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014170C8F8;
    return pWhere;
}
