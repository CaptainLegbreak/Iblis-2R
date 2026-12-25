// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141667198[];   // 0x0000000141667198

struct Capture1407C0D50
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1407C0D50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1407C0D50 tCapture;
};

// 0x0000000140750520
Callable1407C0D50* sub_0000000140750520(const Callable1407C0D50* pThis, Callable1407C0D50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141667198;
    return pWhere;
}
