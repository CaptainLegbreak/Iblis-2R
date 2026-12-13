// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141732A30[];   // 0x0000000141732A30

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

// 0x00000001403B8430
Callable1403B8430* sub_00000001403B8430(const Callable1403B8430* pThis, Callable1403B8430* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141732A30;
    return pWhere;
}
