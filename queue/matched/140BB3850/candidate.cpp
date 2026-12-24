// The virtual copy of a callable: base vtable, captured state, derived vtable.

#include <intrin.h>

struct RefCount_0000000140BB3850
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140BB3850(RefCount_0000000140BB3850* pRep)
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
extern void* g_00000001416A0DC8[];   // 0x00000001416A0DC8

struct Callable_0000000140BB3850
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    void* pField_8;
    RefCount_0000000140BB3850* pRep_10;
};

// 0x0000000140BB3850
Callable_0000000140BB3850* sub_0000000140BB3850(const Callable_0000000140BB3850* pThis, Callable_0000000140BB3850* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pField_8 = pThis->pField_8;
    RefCount_0000000140BB3850* pRep = pThis->pRep_10;
    pWhere->pRep_10 = pRep;
    if (pRep && !IncrementIfNonZero_0000000140BB3850(pRep))
        pWhere->pField_8 = 0;
    pWhere->pVtbl = g_00000001416A0DC8;
    return pWhere;
}
