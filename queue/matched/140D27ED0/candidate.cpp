// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179D010[];   // 0x000000014179D010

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

// 0x0000000140D27ED0
Callable140D27ED0* sub_0000000140D27ED0(const Callable140D27ED0* pThis, Callable140D27ED0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014179D010;
    return pWhere;
}
