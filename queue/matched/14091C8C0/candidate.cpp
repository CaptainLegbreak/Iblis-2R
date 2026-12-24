// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141672810[];   // 0x0000000141672810

struct Capture14098F490
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14098F490
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14098F490 tCapture;
};

// 0x000000014091C8C0
Callable14098F490* sub_000000014091C8C0(const Callable14098F490* pThis, Callable14098F490* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141672810;
    return pWhere;
}
