// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9860[];   // 0x00000001417F9860

struct Capture141343260
{
    void* p00;
    void* p08;
};

struct Callable141343260
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141343260 tCapture;
};

// 0x0000000141343260
Callable141343260* sub_0000000141343260(const Callable141343260* pThis, Callable141343260* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417F9860;
    return pWhere;
}
