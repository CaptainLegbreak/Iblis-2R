// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D1D00[];   // 0x00000001416D1D00

struct Capture14111AC40
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111AC40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111AC40 tCapture;
};

// 0x00000001410965C0
Callable14111AC40* sub_00000001410965C0(const Callable14111AC40* pThis, Callable14111AC40* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D1D00;
    return pWhere;
}
