
#include <intrin.h>

struct RefCount_0000000140561E30
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_0000000140561E30(RefCount_0000000140561E30* pRep)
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
extern void* g_000000014164C7F8[];   // 0x000000014164C7F8

struct Callable_0000000140561E30
{
    void** volatile pVtbl;
    int nField_8;
    char aPad_C[4];
    void* pObject;
    RefCount_0000000140561E30* pRep;
    int nField_20;
};

// 0x0000000140561E30
Callable_0000000140561E30* sub_0000000140561E30(const Callable_0000000140561E30* pThis, Callable_0000000140561E30* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nField_8 = pThis->nField_8;
    pWhere->pObject = pThis->pObject;
    RefCount_0000000140561E30* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_0000000140561E30(pRep))
        pWhere->pObject = 0;
    pWhere->nField_20 = pThis->nField_20;
    pWhere->pVtbl = g_000000014164C7F8;
    return pWhere;
}
