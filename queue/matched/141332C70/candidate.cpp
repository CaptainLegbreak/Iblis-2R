// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F88D8[];   // 0x00000001417F88D8

struct Capture141332C70
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable141332C70
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141332C70 tCapture;
};

// 0x0000000141332C70
Callable141332C70* sub_0000000141332C70(const Callable141332C70* pThis, Callable141332C70* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417F88D8;
    return pWhere;
}
