// The virtual copy of a callable: base vtable, a captured pointer, a 24-byte capture, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141647820[];   // 0x0000000141647820

struct sub_0000000140476420_Capture
{
    void* p0;
    void* p1;
    void* p2;
};

struct sub_0000000140476420_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pValue;
    sub_0000000140476420_Capture tCapture;
};

// 0x0000000140476420
sub_0000000140476420_Callable* sub_0000000140476420(const sub_0000000140476420_Callable* pThis, sub_0000000140476420_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141647820;
    return pWhere;
}
