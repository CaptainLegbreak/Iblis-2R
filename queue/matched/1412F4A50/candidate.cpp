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
extern void* g_00000001417134B0[];   // 0x00000001417134B0

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Ref_1412F4A50
{
    void* pObject;
    RefCount_000000014030DFE0* pRep;
};

__forceinline void Lock_1412F4A50(Ref_1412F4A50* pTo, const Ref_1412F4A50* pFrom)
{
    pTo->pObject = pFrom->pObject;
    RefCount_000000014030DFE0* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_000000014030DFE0(pRep))
        pTo->pObject = 0;
}

struct Callable_1412F4A50
{
    void** pVtbl;                           // 0x00
    Ref_1412F4A50 tFirst;                   // 0x08
    Ref_1412F4A50 tSecond;                  // 0x18
    unsigned long long nValue;              // 0x28
};

// Copies the callable into pWhere: two strong references taken from the weak ones (each empty when its object is gone)
// and the value.
// 0x00000001412F4A50
Callable_1412F4A50* sub_00000001412F4A50(const Callable_1412F4A50* pThis, Callable_1412F4A50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Lock_1412F4A50(&pWhere->tFirst, &pThis->tFirst);
    Lock_1412F4A50(&pWhere->tSecond, &pThis->tSecond);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pCount, (Storage_14006E5A0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417134B0;
    return pWhere;
}
