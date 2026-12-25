// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D24F0[];   // 0x00000001416D24F0

struct Capture14111D040
{
    void* p00;
    void* p08;
};

struct Callable14111D040
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111D040 tCapture;
};

// 0x0000000141098910
Callable14111D040* sub_0000000141098910(const Callable14111D040* pThis, Callable14111D040* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D24F0;
    return pWhere;
}
