// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141753F20[];   // 0x0000000141753F20

struct Capture1407C0D50
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1407C0D50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1407C0D50 tCapture;
};

// 0x00000001407C0D50
Callable1407C0D50* sub_00000001407C0D50(const Callable1407C0D50* pThis, Callable1407C0D50* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141753F20;
    return pWhere;
}
