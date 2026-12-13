// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF700[];   // 0x00000001417BF700

struct Capture14111C320
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111C320
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111C320 tCapture;
};

// 0x000000014111C320
Callable14111C320* sub_000000014111C320(const Callable14111C320* pThis, Callable14111C320* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF700;
    return pWhere;
}
