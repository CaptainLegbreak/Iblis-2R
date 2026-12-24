extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_000000014030DFE0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_000000014030DFE0(RefCount_000000014030DFE0* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141631568[];   // 0x0000000141631568

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Bound_140141690
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pContext;                         // 0x28
    void* pObject;                          // 0x30
    RefCount_000000014030DFE0* pRep;        // 0x38
};

struct Callable_140141690
{
    void** pVtbl;                           // 0x00
    Bound_140141690 tBound;                 // 0x08
};

__forceinline void CopyBound_140141690(Bound_140141690* pTo, const Bound_140141690* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pFrom->nValue);
    pTo->pContext = pFrom->pContext;
    pTo->pObject = pFrom->pObject;
    RefCount_000000014030DFE0* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_000000014030DFE0(pRep))
        pTo->pObject = 0;
}

// Copies the callable into pWhere: the bound value, the context, and a strong reference taken from the weak one (empty
// when the object is gone).
// 0x0000000140141690
Callable_140141690* sub_0000000140141690(const Callable_140141690* pThis, Callable_140141690* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    CopyBound_140141690(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_0000000141631568;
    return pWhere;
}
