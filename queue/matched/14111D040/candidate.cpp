// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BFAA0[];   // 0x00000001417BFAA0

struct Capture14111D040
{
    void* p00;
    void* p08;
};

struct Callable14111D040
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111D040 tCapture;
};

// 0x000000014111D040
Callable14111D040* sub_000000014111D040(const Callable14111D040* pThis, Callable14111D040* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BFAA0;
    return pWhere;
}
