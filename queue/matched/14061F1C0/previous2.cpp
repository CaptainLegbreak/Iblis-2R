// Ported by tools/clone_port.py from the verified 0x00000001403917B0 (sub_00000001403917B0): the same code once relocations are masked.
// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
extern void* g_000000014173BDD8[];   // 0x000000014173BDD8

struct Capture1403917B0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1403917B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1403917B0 tCapture;
};

// 0x000000014061F1C0
Callable1403917B0* sub_000000014061F1C0(const Callable1403917B0* pThis, Callable1403917B0* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014173BDD8;
    return pWhere;
}
