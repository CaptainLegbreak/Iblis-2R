extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141791688[];   // 0x0000000141791688

struct Callable_140C71130
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pOwned;               // 0x10
    void* pContext;             // 0x18
    bool bFlag;                 // 0x20
};

// 0x0000000140C71130
Callable_140C71130* sub_0000000140C71130(Callable_140C71130* pThis, Callable_140C71130* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    void** ppOwned = &pThis->pOwned;
    pWhere->pOwned = *ppOwned;
    *ppOwned = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_0000000141791688;
    return pWhere;
}
