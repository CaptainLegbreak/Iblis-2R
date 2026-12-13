extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BDF28[];   // 0x00000001417BDF28

struct RefBlock_1410FB4E0
{
    void* pVtbl;        // 0x00
    long nUses;         // 0x08
    long nWeaks;        // 0x0C
};

struct Callable_1410FB4E0
{
    void** pVtbl;               // 0x00
    void* pTarget;              // 0x08
    RefBlock_1410FB4E0* pRef;     // 0x10
    void* pContext;             // 0x18
};

// 0x00000001410FB4E0
Callable_1410FB4E0* sub_00000001410FB4E0(const Callable_1410FB4E0* pThis, Callable_1410FB4E0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    RefBlock_1410FB4E0* pRef = pThis->pRef;
    pWhere->pRef = pRef;
    if (pRef)
    {
        _InterlockedExchangeAdd(&pRef->nWeaks, 1);
    }
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_00000001417BDF28;
    return pWhere;
}
