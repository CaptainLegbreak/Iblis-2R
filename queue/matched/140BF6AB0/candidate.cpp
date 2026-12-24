extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4118[];   // 0x00000001416A4118

struct Callable_140BF6AB0
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pOwned;               // 0x10
    void* pContext;             // 0x18
    bool bFlag;                 // 0x20
};

// 0x0000000140BF6AB0
Callable_140BF6AB0* sub_0000000140BF6AB0(Callable_140BF6AB0* pThis, Callable_140BF6AB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    void** ppOwned = &pThis->pOwned;
    pWhere->pOwned = *ppOwned;
    *ppOwned = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_00000001416A4118;
    return pWhere;
}
