extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170B880[];   // 0x000000014170B880

struct Shared_1412B2CF0
{
    char unk0x00[0x0C];
    long volatile nRefCount;                // 0x0C
};
struct Bound_1412B2CF0
{
    Shared_1412B2CF0* pShared;              // 0x00
    unsigned long long aText[5];            // 0x08  string: data 0x08, length 0x10
    void* pExtra;                           // 0x30
};
struct Callable_1412B2CF0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_1412B2CF0 tBound;                 // 0x10
};

__forceinline void CopyBound_1412B2CF0(Bound_1412B2CF0* pTo, const Bound_1412B2CF0* pFrom)
{
    Shared_1412B2CF0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    sub_000000014005CDB0(pTo->aText, (const void*)pFrom->aText[0], pFrom->aText[1]);
    pTo->pExtra = pFrom->pExtra;
}

// Copies the callable into pWhere: the context, then the shared pointer with one more reference, the text and a pointer.
// 0x00000001412B2CF0
Callable_1412B2CF0* sub_00000001412B2CF0(const Callable_1412B2CF0* pThis, Callable_1412B2CF0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_1412B2CF0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_000000014170B880;
    return pWhere;
}
