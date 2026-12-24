extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170BF40[];   // 0x000000014170BF40

struct RefBlock_1412B9860
{
    void* pVtbl;        // 0x00
    long nUses;         // 0x08
    long nWeaks;        // 0x0C
};

struct Callable_1412B9860
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pContext;             // 0x10
    RefBlock_1412B9860* pRef;     // 0x18
};

// 0x00000001412B9860
Callable_1412B9860* sub_00000001412B9860(const Callable_1412B9860* pThis, Callable_1412B9860* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    pWhere->pContext = pThis->pContext;
    RefBlock_1412B9860* pRef = pThis->pRef;
    pWhere->pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pWhere->pVtbl = g_000000014170BF40;
    return pWhere;
}
