// The virtual copy of a callable that holds a counted reference: base vtable, captures, reference taken, derived vtable.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* const g_000000014178F058[];   // 0x000000014178F058

struct RefCounted_140C3BBF0
{
    char unk0x00[0x0C];
    long volatile nRefs;                    // 0x0C
};

struct Callable_140C3BBF0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    RefCounted_140C3BBF0* pShared;          // 0x10
    void* pValue;                           // 0x18
};

// 0x0000000140C3BBF0
Callable_140C3BBF0* sub_0000000140C3BBF0(const Callable_140C3BBF0* pThis, Callable_140C3BBF0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->pShared = pThis->pShared;
    if (pWhere->pShared)
        _InterlockedExchangeAdd(&pWhere->pShared->nRefs, 1);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = (void**)g_000000014178F058;
    return pWhere;
}
