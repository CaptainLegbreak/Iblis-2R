// The virtual copy of a callable with a 56-byte capture: base vtable, captured state, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732448[];   // 0x0000000141732448

struct Capture_0000000140359030
{
    void* aValues[7];
};

struct Callable_0000000140359030
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture_0000000140359030 tCapture;
};

// 0x0000000140359030
Callable_0000000140359030* sub_0000000140359030(const Callable_0000000140359030* pThis, Callable_0000000140359030* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141732448;
    return pWhere;
}
