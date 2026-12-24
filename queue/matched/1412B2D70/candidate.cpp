// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170B8D0[];   // 0x000000014170B8D0

struct Capture141339820
{
    void* p00;
    void* p08;
};

struct Callable141339820
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141339820 tCapture;
};

// 0x00000001412B2D70
Callable141339820* sub_00000001412B2D70(const Callable141339820* pThis, Callable141339820* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014170B8D0;
    return pWhere;
}
