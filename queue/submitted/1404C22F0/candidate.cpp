// The virtual copy of a callable: base vtable, a captured pointer, a 24-byte capture, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141734230[];   // 0x0000000141734230

struct sub_00000001404C22F0_Capture
{
    void* p0;
    void* p1;
    void* p2;
};

struct sub_00000001404C22F0_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    sub_00000001404C22F0_Capture tCapture;
};

// 0x00000001404C22F0
sub_00000001404C22F0_Callable* sub_00000001404C22F0(const sub_00000001404C22F0_Callable* pThis, sub_00000001404C22F0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141734230;
    return pWhere;
}
