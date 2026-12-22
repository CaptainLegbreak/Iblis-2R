// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* gpMissileFunctorVTable[];   // 0x000000014172EA18

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x00000001402E4F70
Callable* sub_00000001402E4F70(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = gpMissileFunctorVTable;
    return pWhere;
}
