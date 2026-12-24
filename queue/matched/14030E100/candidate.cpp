// The virtual copy of a callable with a 56-byte capture: base vtable, captured state, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645CE8[];   // 0x0000000141645CE8

struct Capture_000000014030E100
{
    void* aValues[7];
};

struct Callable_000000014030E100
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture_000000014030E100 tCapture;
};

// 0x000000014030E100
Callable_000000014030E100* sub_000000014030E100(const Callable_000000014030E100* pThis, Callable_000000014030E100* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141645CE8;
    return pWhere;
}
