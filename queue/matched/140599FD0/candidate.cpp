// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417392E0[];   // 0x00000001417392E0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140599FD0
Callable* sub_0000000140599FD0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_00000001417392E0;
    return pWhere;
}
