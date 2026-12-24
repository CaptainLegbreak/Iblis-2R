extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A40E0[];   // 0x00000001416A40E0

struct Callable_140BF5CE0
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pOwned;               // 0x10
    void* pContext;             // 0x18
    bool bFlag;                 // 0x20
};

// 0x0000000140BF5CE0
Callable_140BF5CE0* sub_0000000140BF5CE0(Callable_140BF5CE0* pThis, Callable_140BF5CE0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    void** ppOwned = &pThis->pOwned;
    pWhere->pOwned = *ppOwned;
    *ppOwned = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_00000001416A40E0;
    return pWhere;
}
