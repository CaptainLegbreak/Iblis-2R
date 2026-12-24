// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170C2A0[];   // 0x000000014170C2A0

struct Capture141343260
{
    void* p00;
    void* p08;
};

struct Callable141343260
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141343260 tCapture;
};

// 0x00000001412BC7C0
Callable141343260* sub_00000001412BC7C0(const Callable141343260* pThis, Callable141343260* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014170C2A0;
    return pWhere;
}
