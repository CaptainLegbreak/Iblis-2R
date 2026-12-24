// Ported by tools/clone_port.py from the verified 0x0000000140346530 (sub_0000000140346530): the same code once relocations are masked.
// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164F280[];   // 0x000000014164F280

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

// 0x00000001405AF9B0
Callable1403917B0* sub_00000001405AF9B0(const Callable1403917B0* pThis, Callable1403917B0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014164F280;
    return pWhere;
}
