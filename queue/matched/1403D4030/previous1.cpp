// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141646908[];   // 0x0000000141646908

struct Capture14042BE00
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14042BE00
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14042BE00 tCapture;
};

// 0x00000001403D4030
Callable14042BE00* sub_00000001403D4030(const Callable14042BE00* pThis, Callable14042BE00* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141646908;
    return pWhere;
}
