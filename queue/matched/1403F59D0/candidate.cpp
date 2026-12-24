// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141647410[];   // 0x0000000141647410

struct Capture1408DD1C0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1408DD1C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1408DD1C0 tCapture;
};

// 0x00000001403F59D0
Callable1408DD1C0* sub_00000001403F59D0(const Callable1408DD1C0* pThis, Callable1408DD1C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141647410;
    return pWhere;
}
