// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416723E8[];   // 0x00000001416723E8

struct Capture140983A80
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable140983A80
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140983A80 tCapture;
};

// 0x0000000140910EE0
Callable140983A80* sub_0000000140910EE0(const Callable140983A80* pThis, Callable140983A80* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416723E8;
    return pWhere;
}
