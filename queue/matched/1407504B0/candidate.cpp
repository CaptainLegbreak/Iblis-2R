// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416671C8[];   // 0x00000001416671C8

struct Capture1407C0CE0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1407C0CE0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1407C0CE0 tCapture;
};

// 0x00000001407504B0
Callable1407C0CE0* sub_00000001407504B0(const Callable1407C0CE0* pThis, Callable1407C0CE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416671C8;
    return pWhere;
}
