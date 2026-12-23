extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417541C0[];   // 0x00000001417541C0

struct Callable_1407C6600
{
    void** pVtbl;       // 0x00
    void* pTarget;      // 0x08
    void* pBegin;       // 0x10
    void* pEnd;         // 0x18
    void* pContext;     // 0x20
};

// 0x00000001407C6600
Callable_1407C6600* sub_00000001407C6600(Callable_1407C6600* pThis, Callable_1407C6600* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->pTarget = pThis->pTarget;
    pWhere->pBegin = pThis->pBegin;
    pWhere->pEnd = pThis->pEnd;
    pThis->pBegin = nullptr;
    pThis->pEnd = nullptr;
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_00000001417541C0;
    return pWhere;
}
