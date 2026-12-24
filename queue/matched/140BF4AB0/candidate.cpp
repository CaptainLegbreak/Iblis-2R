// The virtual copy of a callable that holds a counted reference: base vtable, captures, reference taken, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3FF0[];   // 0x00000001416A3FF0

struct RefCounted_140BF4AB0
{
    char unk0x00[0x0C];
    long volatile nRefs;                    // 0x0C
};

struct Callable_140BF4AB0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    RefCounted_140BF4AB0* pShared;          // 0x10
    void* pValue;                           // 0x18
};

// 0x0000000140BF4AB0
Callable_140BF4AB0* sub_0000000140BF4AB0(const Callable_140BF4AB0* pThis, Callable_140BF4AB0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->pShared = pThis->pShared;
    if (pWhere->pShared)
        _InterlockedExchangeAdd(&pWhere->pShared->nRefs, 1);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_00000001416A3FF0;
    return pWhere;
}
