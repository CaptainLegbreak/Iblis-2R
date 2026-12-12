// The virtual move of a one-pointer callable: base vtable, captured value taken over, derived vtable.
extern void* g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417589D0[];   // 0x00000001417589D0

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014083BFF0
Callable* sub_000000014083BFF0(Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pThis->pCapture = 0;
    pWhere->pVtbl = g_00000001417589D0;
    return pWhere;
}
