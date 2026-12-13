// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417619A8[];   // 0x00000001417619A8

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

// 0x00000001409CCDB0
Callable1409CCDB0* sub_00000001409CCDB0(const Callable1409CCDB0* pThis, Callable1409CCDB0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001417619A8;
    return pWhere;
}
