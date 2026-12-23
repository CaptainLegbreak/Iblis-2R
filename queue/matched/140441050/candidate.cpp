// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733DF0[];   // 0x0000000141733DF0

struct Capture1408DD1C0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1408DD1C0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1408DD1C0 tCapture;
};

// 0x0000000140441050
Callable1408DD1C0* sub_0000000140441050(const Callable1408DD1C0* pThis, Callable1408DD1C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141733DF0;
    return pWhere;
}
