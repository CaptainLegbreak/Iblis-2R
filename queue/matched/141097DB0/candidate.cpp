// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1DF0[];   // 0x00000001416D1DF0

struct Capture14111C4A0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111C4A0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111C4A0 tCapture;
};

// 0x0000000141097DB0
Callable14111C4A0* sub_0000000141097DB0(const Callable14111C4A0* pThis, Callable14111C4A0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D1DF0;
    return pWhere;
}
