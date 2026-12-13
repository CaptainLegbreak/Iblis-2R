// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733C48[];   // 0x0000000141733C48

struct Capture14042BE00
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14042BE00
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14042BE00 tCapture;
};

// 0x000000014042BE00
Callable14042BE00* sub_000000014042BE00(const Callable14042BE00* pThis, Callable14042BE00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141733C48;
    return pWhere;
}
