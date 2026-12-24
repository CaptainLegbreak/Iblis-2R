// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AFA60[];   // 0x00000001416AFA60

struct Capture140D27ED0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable140D27ED0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140D27ED0 tCapture;
};

// 0x0000000140CA52C0
Callable140D27ED0* sub_0000000140CA52C0(const Callable140D27ED0* pThis, Callable140D27ED0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416AFA60;
    return pWhere;
}
