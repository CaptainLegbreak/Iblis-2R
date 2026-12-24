extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0918[];   // 0x00000001416D0918

struct RefBlock_141077040
{
    void* pVtbl;        // 0x00
    long nUses;         // 0x08
    long nWeaks;        // 0x0C
};

struct Callable_141077040
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    RefBlock_141077040* pRef;     // 0x10
    void* pContext;             // 0x18
};

// 0x0000000141077040
Callable_141077040* sub_0000000141077040(const Callable_141077040* pThis, Callable_141077040* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    RefBlock_141077040* pRef = pThis->pRef;
    pWhere->pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_00000001416D0918;
    return pWhere;
}
