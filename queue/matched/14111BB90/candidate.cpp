// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF890[];   // 0x00000001417BF890

struct Capture14111BB90
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111BB90
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111BB90 tCapture;
};

// 0x000000014111BB90
Callable14111BB90* sub_000000014111BB90(const Callable14111BB90* pThis, Callable14111BB90* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF890;
    return pWhere;
}
