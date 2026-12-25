// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D20F0[];   // 0x00000001416D20F0

struct Capture14111BB90
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111BB90
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111BB90 tCapture;
};

// 0x00000001410974E0
Callable14111BB90* sub_00000001410974E0(const Callable14111BB90* pThis, Callable14111BB90* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D20F0;
    return pWhere;
}
