// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141725FA8[];   // 0x0000000141725FA8

struct Capture14143CE80
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14143CE80
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14143CE80 tCapture;
};

// 0x00000001413ADFF0
Callable14143CE80* sub_00000001413ADFF0(const Callable14143CE80* pThis, Callable14143CE80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141725FA8;
    return pWhere;
}
