// The virtual copy of a callable with a 56-byte capture: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645D18[];   // 0x0000000141645D18

struct Capture_000000014030DD90
{
    void* aValues[7];
};

struct Callable_000000014030DD90
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture_000000014030DD90 tCapture;
};

// 0x000000014030DD90
Callable_000000014030DD90* sub_000000014030DD90(const Callable_000000014030DD90* pThis, Callable_000000014030DD90* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141645D18;
    return pWhere;
}
