// The virtual copy of a callable holding a pointer and a 24-byte value: base vtable, captures, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE358[];   // 0x00000001417BE358

struct sub_00000001411022A0_Value
{
    unsigned long long n0;
    unsigned long long n8;
    double f10;
};

struct sub_00000001411022A0_Callable
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pCapture;
    sub_00000001411022A0_Value tValue;
};

// 0x00000001411022A0
sub_00000001411022A0_Callable* sub_00000001411022A0(const sub_00000001411022A0_Callable* pThis, sub_00000001411022A0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->tValue = pThis->tValue;
    pWhere->pVtbl = g_00000001417BE358;
    return pWhere;
}
