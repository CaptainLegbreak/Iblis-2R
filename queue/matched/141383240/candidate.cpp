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
extern void* g_00000001417FFC38[];   // 0x00000001417FFC38

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Ref_141383240
{
    void* pObject;
    RefCount_0000000140359280* pRep;
};

__forceinline void Lock_141383240(Ref_141383240* pTo, const Ref_141383240* pFrom)
{
    pTo->pObject = pFrom->pObject;
    RefCount_0000000140359280* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000140359280(pRep))
        pTo->pObject = 0;
}

struct Callable_141383240
{
    void** pVtbl;                           // 0x00
    Ref_141383240 tFirst;                   // 0x08
    Ref_141383240 tSecond;                  // 0x18
    unsigned long long nValue;              // 0x28
};

// Copies the callable into pWhere: two strong references taken from the weak ones (each empty when its object is gone)
// and the value.
// 0x0000000141383240
Callable_141383240* sub_0000000141383240(const Callable_141383240* pThis, Callable_141383240* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    Lock_141383240(&pWhere->tFirst, &pThis->tFirst);
    Lock_141383240(&pWhere->tSecond, &pThis->tSecond);
    unsigned long long* pCount = &pWhere->nValue;
    *pCount = 1;
    sub_00000001400781C0((Storage_1400781C0*)pCount, (Storage_1400781C0*)&pThis->nValue);
    pWhere->pVtbl = g_00000001417FFC38;
    return pWhere;
}
