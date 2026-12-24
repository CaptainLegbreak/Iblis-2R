// The virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141645D98[];   // 0x0000000141645D98

struct sub_000000014030DA70_Capture
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    void* p4;
};

struct sub_000000014030DA70_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_000000014030DA70_Capture tCapture;
};

// 0x000000014030DA70
sub_000000014030DA70_Callable* sub_000000014030DA70(const sub_000000014030DA70_Callable* pThis, sub_000000014030DA70_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141645D98;
    return pWhere;
}
