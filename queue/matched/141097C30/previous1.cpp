// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2330[];   // 0x00000001416D2330

struct Capture14111C320
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111C320
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111C320 tCapture;
};

// 0x0000000141097C30
Callable14111C320* sub_0000000141097C30(const Callable14111C320* pThis, Callable14111C320* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D2330;
    return pWhere;
}
