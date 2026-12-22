extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000140359280
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140359280(RefCount_0000000140359280* pRep)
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

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014171D628[];   // 0x000000014171D628

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Bound_14016FBD0
{
    unsigned long long nValue;              // 0x00
    char unk0x08[0x28 - 0x08];
    void* pContext;                         // 0x28
    void* pObject;                          // 0x30
    RefCount_0000000140359280* pRep;        // 0x38
};

struct Callable_14016FBD0
{
    void** pVtbl;                           // 0x00
    Bound_14016FBD0 tBound;                 // 0x08
};

__forceinline void CopyBound_14016FBD0(Bound_14016FBD0* pTo, const Bound_14016FBD0* pFrom)
{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pFrom->nValue);
    pTo->pContext = pFrom->pContext;
    pTo->pObject = pFrom->pObject;
    RefCount_0000000140359280* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000140359280(pRep))
        pTo->pObject = 0;
}

// Copies the callable into pWhere: the bound value, the context, and a strong reference taken from the weak one (empty
// when the object is gone).
// 0x000000014016FBD0
Callable_14016FBD0* sub_000000014016FBD0(const Callable_14016FBD0* pThis, Callable_14016FBD0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_14016FBD0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_000000014171D628;
    return pWhere;
}
