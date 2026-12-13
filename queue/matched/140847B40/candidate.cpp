// The virtual copy of a callable: base vtable, a value, a weakly held object locked if still alive, derived vtable.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_0000000140847B40
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140847B40(RefCount_0000000140847B40* pRep)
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

extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_0000000141758E88[];   // 0x0000000141758E88

struct Callable_0000000140847B40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;   // 0x08
    void* pObject;   // 0x10
    RefCount_0000000140847B40* pRep;   // 0x18
};

// 0x0000000140847B40
Callable_0000000140847B40* sub_0000000140847B40(const Callable_0000000140847B40* pThis, Callable_0000000140847B40* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    pWhere->nValue = pThis->nValue;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000140847B40* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000140847B40(pRep))
        pWhere->pObject = 0;
    pWhere->pVtbl = g_0000000141758E88;
    return pWhere;
}
