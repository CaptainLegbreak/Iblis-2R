// The virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736530[];   // 0x0000000141736530

struct sub_00000001404D5B20_Capture
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    void* p4;
};

struct sub_00000001404D5B20_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_00000001404D5B20_Capture tCapture;
};

// 0x00000001404D5B20
sub_00000001404D5B20_Callable* sub_00000001404D5B20(const sub_00000001404D5B20_Callable* pThis, sub_00000001404D5B20_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141736530;
    return pWhere;
}
