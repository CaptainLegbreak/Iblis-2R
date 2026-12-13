// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175F5D0[];   // 0x000000014175F5D0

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

// 0x0000000140983A80
Callable140983A80* sub_0000000140983A80(const Callable140983A80* pThis, Callable140983A80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_000000014175F5D0;
    return pWhere;
}
