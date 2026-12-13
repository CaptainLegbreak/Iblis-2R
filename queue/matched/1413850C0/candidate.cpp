// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418000C0[];   // 0x00000001418000C0

struct Capture1413850C0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1413850C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1413850C0 tCapture;
};

// 0x00000001413850C0
Callable1413850C0* sub_00000001413850C0(const Callable1413850C0* pThis, Callable1413850C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001418000C0;
    return pWhere;
}
