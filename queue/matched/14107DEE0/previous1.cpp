// The virtual copy of a callable holding a pointer and a 24-byte value: base vtable, captures, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0E18[];   // 0x00000001416D0E18

struct sub_000000014107DEE0_Value
{
    unsigned long long n0;
    unsigned long long n8;
    double f10;
};

struct sub_000000014107DEE0_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pCapture;
    sub_000000014107DEE0_Value tValue;
};

// 0x000000014107DEE0
sub_000000014107DEE0_Callable* sub_000000014107DEE0(const sub_000000014107DEE0_Callable* pThis, sub_000000014107DEE0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->tValue = pThis->tValue;
    pWhere->pVtbl = g_00000001416D0E18;
    return pWhere;
}
