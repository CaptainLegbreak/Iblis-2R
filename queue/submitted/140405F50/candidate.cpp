// The virtual copy of a three-value callable: base vtable, captured values, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141733818[];   // 0x0000000141733818

struct Capture140405F50
{
    void* p00;
    void* p08;
    void* p10;
};

struct Callable140405F50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Capture140405F50 tCapture;
};

// 0x0000000140405F50
Callable140405F50* sub_0000000140405F50(const Callable140405F50* pThis, Callable140405F50* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_0000000141733818;
    return pWhere;
}
