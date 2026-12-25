// The virtual copy of a callable with a two-pointer capture: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166E370[];   // 0x000000014166E370

struct Capture_14086C750
{
    void* pFirst;
    void* pSecond;
};

struct Callable_14086C750
{
    void** pVtbl;
    Capture_14086C750 tCapture;
};

// 0x000000014086C750
Callable_14086C750* sub_000000014086C750(const Callable_14086C750* pThis, Callable_14086C750* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Capture_14086C750* pTo = &pWhere->tCapture;
    *pTo = pThis->tCapture;
    pWhere->pVtbl = g_000000014166E370;
    return pWhere;
}
