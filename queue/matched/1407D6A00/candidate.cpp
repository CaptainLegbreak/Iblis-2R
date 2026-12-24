// The virtual copy of a callable: base vtable, a value, a weakly held object locked if still alive, derived vtable.

#include <intrin.h>

struct RefCount_00000001407D6A00
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001407D6A00(RefCount_00000001407D6A00* pRep)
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

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166BCF0[];   // 0x000000014166BCF0

struct Callable_00000001407D6A00
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    int nValue;   // 0x08
    void* pObject;   // 0x10
    RefCount_00000001407D6A00* pRep;   // 0x18
};

// 0x00000001407D6A00
Callable_00000001407D6A00* sub_00000001407D6A00(const Callable_00000001407D6A00* pThis, Callable_00000001407D6A00* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    pWhere->nValue = pThis->nValue;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001407D6A00* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001407D6A00(pRep))
        pWhere->pObject = 0;
    pWhere->pVtbl = g_000000014166BCF0;
    return pWhere;
}
