// Ported by tools/clone_port.py from the verified 0x00000001403917B0 (sub_00000001403917B0): the same code once relocations are masked.
// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417BF640[];   // 0x00000001417BF640
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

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

// 0x000000014111AE80
Callable1403917B0* sub_000000014111AE80(const Callable1403917B0* pThis, Callable1403917B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = (void**)g_00000001417BF640;
    return pWhere;
}
