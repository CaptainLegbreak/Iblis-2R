// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141711960[];   // 0x0000000141711960

struct Capture14136C100
{
    void* p00;
    void* p08;
};

struct Callable14136C100
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14136C100 tCapture;
};

// 0x00000001412DD8A0
Callable14136C100* sub_00000001412DD8A0(const Callable14136C100* pThis, Callable14136C100* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141711960;
    return pWhere;
}
