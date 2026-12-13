// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF860[];   // 0x00000001417BF860

struct Capture14111B210
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14111B210
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14111B210 tCapture;
};

// 0x000000014111B210
Callable14111B210* sub_000000014111B210(const Callable14111B210* pThis, Callable14111B210* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417BF860;
    return pWhere;
}
