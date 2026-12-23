// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_000000014171D610[];   // 0x000000014171D610

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x000000014016EB20
Callable* sub_000000014016EB20(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_000000014171D610;
    return pWhere;
}
