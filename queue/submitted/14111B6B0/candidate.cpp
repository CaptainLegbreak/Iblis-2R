// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF7F0[];   // 0x00000001417BF7F0

struct Capture14111B6B0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111B6B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111B6B0 tCapture;
};

// 0x000000014111B6B0
Callable14111B6B0* sub_000000014111B6B0(const Callable14111B6B0* pThis, Callable14111B6B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF7F0;
    return pWhere;
}
