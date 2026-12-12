// The virtual copy of a callable holding a pointer and a 24-byte value: base vtable, captures, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE358[];   // 0x00000001417BE358

struct Value_1411022A0
{
    unsigned long long n0;
    unsigned long long n8;
    double f10;
};

struct Callable
{
    void** pVtbl;
    void* pCapture;
    Value_1411022A0 tValue;
};

// 0x00000001411022A0
Callable* sub_00000001411022A0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->tValue = pThis->tValue;
    pWhere->pVtbl = g_00000001417BE358;
    return pWhere;
}
