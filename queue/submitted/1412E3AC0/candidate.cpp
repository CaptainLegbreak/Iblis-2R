// Ported by tools/clone_port.py from the verified 0x0000000141098910 (sub_0000000141098910): the same code once relocations are masked.
// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141712238[];   // 0x0000000141712238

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

// 0x00000001412E3AC0
Callable14111D040* sub_00000001412E3AC0(const Callable14111D040* pThis, Callable14111D040* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141712238;
    return pWhere;
}
