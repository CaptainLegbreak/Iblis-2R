// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175FA10[];   // 0x000000014175FA10

struct Capture14098F490
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14098F490
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14098F490 tCapture;
};

// 0x000000014098F490
Callable14098F490* sub_000000014098F490(const Callable14098F490* pThis, Callable14098F490* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014175FA10;
    return pWhere;
}
