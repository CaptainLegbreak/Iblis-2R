// The virtual copy of a callable with a 40-byte capture: base vtable, capture, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417324C8[];   // 0x00000001417324C8

struct sub_0000000140358C90_Capture
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    void* p4;
};

struct sub_0000000140358C90_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    sub_0000000140358C90_Capture tCapture;
};

// 0x0000000140358C90
sub_0000000140358C90_Callable* sub_0000000140358C90(const sub_0000000140358C90_Callable* pThis, sub_0000000140358C90_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417324C8;
    return pWhere;
}
