// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416461A8[];   // 0x00000001416461A8

struct Capture1403B8430
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable1403B8430
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture1403B8430 tCapture;
};

// 0x000000014036C700
Callable1403B8430* sub_000000014036C700(const Callable1403B8430* pThis, Callable1403B8430* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416461A8;
    return pWhere;
}
