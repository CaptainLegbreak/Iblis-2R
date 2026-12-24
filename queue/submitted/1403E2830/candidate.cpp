// The virtual copy of a callable: base vtable, captured values, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416469D0[];   // 0x00000001416469D0

struct Callable
{
    void** pVtbl;
    void* pCapture;                         // 0x08
    struct { int a[3]; } tCapture;          // 0x10
};

// 0x00000001403E2830
Callable* sub_00000001403E2830(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->tCapture = pThis->tCapture;
    pWhere->pVtbl = g_00000001416469D0;
    return pWhere;
}
