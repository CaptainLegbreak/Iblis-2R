// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141713830[];   // 0x0000000141713830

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

// 0x00000001412F68F0
Callable1413850C0* sub_00000001412F68F0(const Callable1413850C0* pThis, Callable1413850C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141713830;
    return pWhere;
}
