// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141646558[];   // 0x0000000141646558

struct Capture140406120
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable140406120
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140406120 tCapture;
};

// 0x00000001403AD6E0
Callable140406120* sub_00000001403AD6E0(const Callable140406120* pThis, Callable140406120* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141646558;
    return pWhere;
}
