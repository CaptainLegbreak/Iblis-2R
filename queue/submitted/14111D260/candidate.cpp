// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF8F0[];   // 0x00000001417BF8F0

struct Capture14111D260
{
    void* p00;
    void* p08;
};

struct Callable14111D260
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111D260 tCapture;
};

// 0x000000014111D260
Callable14111D260* sub_000000014111D260(const Callable14111D260* pThis, Callable14111D260* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF8F0;
    return pWhere;
}
