// The virtual copy of a callable that holds a counted reference: base vtable, captures, reference taken, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417914D8[];   // 0x00000001417914D8

struct RefCounted_140C6F440
{
    char unk0x00[0x0C];
    long volatile nRefs;                    // 0x0C
};

struct Callable_140C6F440
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    void* pValue;                           // 0x10
    RefCounted_140C6F440* pShared;          // 0x18
};

// 0x0000000140C6F440
Callable_140C6F440* sub_0000000140C6F440(const Callable_140C6F440* pThis, Callable_140C6F440* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->pValue = pThis->pValue;
    pWhere->pShared = pThis->pShared;
    if (pWhere->pShared)
        _InterlockedExchangeAdd(&pWhere->pShared->nRefs, 1);
    pWhere->pVtbl = g_00000001417914D8;
    return pWhere;
}
