// The virtual copy of a four-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014179CB58[];   // 0x000000014179CB58

struct Capture140D16940
{
    void* p00;
    void* p08;
    void* p10;
    void* p18;
};

struct Callable140D16940
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140D16940 tCapture;
};

// 0x0000000140D16940
Callable140D16940* sub_0000000140D16940(const Callable140D16940* pThis, Callable140D16940* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014179CB58;
    return pWhere;
}
