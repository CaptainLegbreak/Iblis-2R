// The virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141649AC8[];   // 0x0000000141649AC8

struct sub_0000000140489400_Capture
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    void* p4;
};

struct sub_0000000140489400_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_0000000140489400_Capture tCapture;
};

// 0x0000000140489400
sub_0000000140489400_Callable* sub_0000000140489400(const sub_0000000140489400_Callable* pThis, sub_0000000140489400_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141649AC8;
    return pWhere;
}
