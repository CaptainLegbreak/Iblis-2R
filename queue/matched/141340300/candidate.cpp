extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F94A8[];   // 0x00000001417F94A8

struct RefBlock_141340300
{
    void* pVtbl;        // 0x00
    long nUses;         // 0x08
    long nWeaks;        // 0x0C
};

struct Callable_141340300
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    void* pContext;             // 0x10
    RefBlock_141340300* pRef;     // 0x18
};

// 0x0000000141340300
Callable_141340300* sub_0000000141340300(const Callable_141340300* pThis, Callable_141340300* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    pWhere->pContext = pThis->pContext;
    RefBlock_141340300* pRef = pThis->pRef;
    pWhere->pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pWhere->pVtbl = g_00000001417F94A8;
    return pWhere;
}
