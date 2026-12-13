// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FEEC0[];   // 0x00000001417FEEC0

struct Capture14136C160
{
    void* p00;
    void* p08;
};

struct Callable14136C160
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14136C160 tCapture;
};

// 0x000000014136C160
Callable14136C160* sub_000000014136C160(const Callable14136C160* pThis, Callable14136C160* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417FEEC0;
    return pWhere;
}
