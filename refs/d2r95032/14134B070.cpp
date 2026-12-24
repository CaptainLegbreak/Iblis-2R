extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F9EF8[];   // 0x00000001417F9EF8

struct RefBlock_14134B070
{
    void* pVtbl;        // 0x00
    long nUses;         // 0x08
    long nWeaks;        // 0x0C
};

struct Callable_14134B070
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pContext;             // 0x10
    RefBlock_14134B070* pRef;     // 0x18
};

// 0x000000014134B070
Callable_14134B070* sub_000000014134B070(const Callable_14134B070* pThis, Callable_14134B070* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    pWhere->pContext = pThis->pContext;
    RefBlock_14134B070* pRef = pThis->pRef;
    pWhere->pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pWhere->pVtbl = g_00000001417F9EF8;
    return pWhere;
}
