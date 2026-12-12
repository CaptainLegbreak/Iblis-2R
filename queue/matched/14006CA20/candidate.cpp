// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_00000001417179D0[];   // 0x00000001417179D0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014006CA20
Callable* sub_000000014006CA20(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417179D0;
    return pWhere;
}
