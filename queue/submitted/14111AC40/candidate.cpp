// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF670[];   // 0x00000001417BF670

struct Capture14111AC40
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111AC40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111AC40 tCapture;
};

// 0x000000014111AC40
Callable14111AC40* sub_000000014111AC40(const Callable14111AC40* pThis, Callable14111AC40* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF670;
    return pWhere;
}
