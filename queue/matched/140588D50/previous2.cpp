// The virtual copy of a callable: base vtable, captured state, derived vtable.

#include <intrin.h>

struct RefCount_0000000140588D50
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140588D50(RefCount_0000000140588D50* pRep)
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
extern void* g_000000014164E4C0[];   // 0x000000014164E4C0

struct Callable_0000000140588D50
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nField_8;
    char aPad_C[4];
    void* pField_10;
    RefCount_0000000140588D50* pRep_18;
};

// 0x0000000140588D50
Callable_0000000140588D50* sub_0000000140588D50(const Callable_0000000140588D50* pThis, Callable_0000000140588D50* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pField_10 = pThis->pField_10;
    RefCount_0000000140588D50* pRep = pThis->pRep_18;
    pWhere->pRep_18 = pRep;
    if (pRep && !IncrementIfNonZero_0000000140588D50(pRep))
        pWhere->pField_10 = 0;
    pWhere->pVtbl = g_000000014164E4C0;
    return pWhere;
}
