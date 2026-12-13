// The virtual copy of a callable that captures three doubles: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733DF0[];   // 0x0000000141733DF0

struct Capture_140441050 { double a[2]; double c; };

struct Callable_140441050
{
    void** pVtbl;
    Capture_140441050 tCapture;
};

// 0x0000000140441050
Callable_140441050* sub_0000000140441050(const Callable_140441050* pThis, Callable_140441050* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141733DF0;
    return pWhere;
}
