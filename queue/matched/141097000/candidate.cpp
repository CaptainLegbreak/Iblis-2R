// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2180[];   // 0x00000001416D2180

struct Capture14111B6B0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111B6B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111B6B0 tCapture;
};

// 0x0000000141097000
Callable14111B6B0* sub_0000000141097000(const Callable14111B6B0* pThis, Callable14111B6B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D2180;
    return pWhere;
}
