// Ported by tools/clone_port.py from the verified 0x0000000140346530 (sub_0000000140346530): the same code once relocations are masked.
// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_00000001416D2000[];   // 0x00000001416D2000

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

// 0x0000000141096800
Callable1403917B0* sub_0000000141096800(const Callable1403917B0* pThis, Callable1403917B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = (void**)g_00000001416D2000;
    return pWhere;
}
