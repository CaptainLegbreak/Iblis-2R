// The virtual copy of a two-value callable: base vtable, captured pair, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F8D88[];   // 0x00000001417F8D88

struct Capture141339820
{
    void* p00;
    void* p08;
};

struct Callable141339820
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture141339820 tCapture;
};

// 0x0000000141339820
Callable141339820* sub_0000000141339820(const Callable141339820* pThis, Callable141339820* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417F8D88;
    return pWhere;
}
