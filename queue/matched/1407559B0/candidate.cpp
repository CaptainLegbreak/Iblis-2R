extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_0000000141667390[];   // 0x0000000141667390

struct Callable_1407559B0
{
    void** pVtbl;       // 0x00
    void* pTarget;      // 0x08
    void* pBegin;       // 0x10
    void* pEnd;         // 0x18
    void* pContext;     // 0x20
};

// 0x00000001407559B0
Callable_1407559B0* sub_00000001407559B0(Callable_1407559B0* pThis, Callable_1407559B0* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    pWhere->pTarget = pThis->pTarget;
    pWhere->pBegin = pThis->pBegin;
    pWhere->pEnd = pThis->pEnd;
    pThis->pBegin = nullptr;
    pThis->pEnd = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_0000000141667390;
    return pWhere;
}
