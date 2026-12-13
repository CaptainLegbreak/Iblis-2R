extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417916C0[];   // 0x00000001417916C0

struct Callable_140C71F00
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pOwned;               // 0x10
    void* pContext;             // 0x18
    bool bFlag;                 // 0x20
};

// 0x0000000140C71F00
Callable_140C71F00* sub_0000000140C71F00(Callable_140C71F00* pThis, Callable_140C71F00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    void** ppOwned = &pThis->pOwned;
    pWhere->pOwned = *ppOwned;
    *ppOwned = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_00000001417916C0;
    return pWhere;
}
