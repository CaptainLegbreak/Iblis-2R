// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416727B0[];   // 0x00000001416727B0

struct Capture14098F3D0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable14098F3D0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture14098F3D0 tCapture;
};

// 0x000000014091C800
Callable14098F3D0* sub_000000014091C800(const Callable14098F3D0* pThis, Callable14098F3D0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416727B0;
    return pWhere;
}
