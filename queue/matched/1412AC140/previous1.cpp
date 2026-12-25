// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170B310[];   // 0x000000014170B310

struct Capture141332C70
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable141332C70
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141332C70 tCapture;
};

// 0x00000001412AC140
Callable141332C70* sub_00000001412AC140(const Callable141332C70* pThis, Callable141332C70* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014170B310;
    return pWhere;
}
