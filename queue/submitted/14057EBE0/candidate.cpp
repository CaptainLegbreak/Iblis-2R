// The virtual copy of a callable with a three-word capture: base vtable, captured pair, derived vtable.
extern const void* g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164E2F8[];   // 0x000000014164E2F8

struct Capture_14057EBE0
{
    void* pFirst;
    void* pSecond;
    void* pThird;
};

struct Callable_14057EBE0
{
    void** pVtbl;
    Capture_14057EBE0 tCapture;
};

// 0x000000014057EBE0
Callable_14057EBE0* sub_000000014057EBE0(const Callable_14057EBE0* pThis, Callable_14057EBE0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    Capture_14057EBE0* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014164E2F8;
    return pWhere;
}
