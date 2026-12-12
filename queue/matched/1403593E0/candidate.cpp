// The virtual copy of a callable with a 56-byte capture: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732418[];   // 0x0000000141732418

struct Capture_00000001403593E0
{
    void* aValues[7];
};

struct Callable_00000001403593E0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture_00000001403593E0 tCapture;
};

// 0x00000001403593E0
Callable_00000001403593E0* sub_00000001403593E0(const Callable_00000001403593E0* pThis, Callable_00000001403593E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141732418;
    return pWhere;
}
