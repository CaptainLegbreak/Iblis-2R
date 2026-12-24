// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2390[];   // 0x00000001416D2390

struct Capture14111B210
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111B210
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111B210 tCapture;
};

// 0x0000000141096B60
Callable14111B210* sub_0000000141096B60(const Callable14111B210* pThis, Callable14111B210* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416D2390;
    return pWhere;
}
