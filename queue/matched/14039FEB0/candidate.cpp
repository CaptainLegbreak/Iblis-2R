// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417327A0[];   // 0x00000001417327A0

struct Capture14039FEB0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14039FEB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14039FEB0 tCapture;
};

// 0x000000014039FEB0
Callable14039FEB0* sub_000000014039FEB0(const Callable14039FEB0* pThis, Callable14039FEB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417327A0;
    return pWhere;
}
