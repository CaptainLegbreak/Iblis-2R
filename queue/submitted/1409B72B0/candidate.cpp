// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417612B0[];   // 0x00000001417612B0

struct Capture1409B72B0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1409B72B0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1409B72B0 tCapture;
};

// 0x00000001409B72B0
Callable1409B72B0* sub_00000001409B72B0(const Callable1409B72B0* pThis, Callable1409B72B0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417612B0;
    return pWhere;
}
