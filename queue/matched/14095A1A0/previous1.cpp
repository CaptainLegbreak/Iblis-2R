// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141674758[];   // 0x0000000141674758

struct Capture1409CCDB0
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1409CCDB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1409CCDB0 tCapture;
};

// 0x000000014095A1A0
Callable1409CCDB0* sub_000000014095A1A0(const Callable1409CCDB0* pThis, Callable1409CCDB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141674758;
    return pWhere;
}
