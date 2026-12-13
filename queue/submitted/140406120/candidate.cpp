// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733878[];   // 0x0000000141733878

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

// 0x0000000140406120
Callable140406120* sub_0000000140406120(const Callable140406120* pThis, Callable140406120* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141733878;
    return pWhere;
}
