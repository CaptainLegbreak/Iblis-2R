extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F8E88[];   // 0x00000001417F8E88

struct Shared_1413397A0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                // 0x0C
};
struct Bound_1413397A0
{
    Shared_1413397A0* pShared;              // 0x00
    unsigned long long aText[5];            // 0x08  string: data 0x08, length 0x10
    void* pExtra;                           // 0x30
};
struct Callable_1413397A0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1413397A0 tBound;                 // 0x10
};

__forceinline void CopyBound_1413397A0(Bound_1413397A0* pTo, const Bound_1413397A0* pFrom)
{
    Shared_1413397A0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    sub_000000014005CDA0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the shared pointer with one more reference, the text and a pointer.
// 0x00000001413397A0
Callable_1413397A0* sub_00000001413397A0(const Callable_1413397A0* pThis, Callable_1413397A0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    CopyBound_1413397A0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001417F8E88;
    return pWhere;
}
