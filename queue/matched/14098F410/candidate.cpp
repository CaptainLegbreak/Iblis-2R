// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175F9B0[];   // 0x000000014175F9B0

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

// 0x000000014098F410
Callable14098F410* sub_000000014098F410(const Callable14098F410* pThis, Callable14098F410* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014175F9B0;
    return pWhere;
}
