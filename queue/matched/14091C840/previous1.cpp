// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416727E0[];   // 0x00000001416727E0

struct Capture14098F410
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14098F410
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14098F410 tCapture;
};

// 0x000000014091C840
Callable14098F410* sub_000000014091C840(const Callable14098F410* pThis, Callable14098F410* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416727E0;
    return pWhere;
}
