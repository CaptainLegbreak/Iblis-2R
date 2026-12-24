// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141646598[];   // 0x0000000141646598

struct Capture140405F50
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable140405F50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140405F50 tCapture;
};

// 0x00000001403AD560
Callable140405F50* sub_00000001403AD560(const Callable140405F50* pThis, Callable140405F50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141646598;
    return pWhere;
}
