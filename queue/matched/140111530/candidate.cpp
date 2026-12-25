// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141630518[];   // 0x0000000141630518

struct Callable_0000000140111530
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140111530
Callable_0000000140111530* sub_0000000140111530(const Callable_0000000140111530* pThis, Callable_0000000140111530* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141630518;
    return pWhere;
}
