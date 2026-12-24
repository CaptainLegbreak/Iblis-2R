
#include <intrin.h>

struct RefCount_00000001407DB070
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_00000001407DB070(RefCount_00000001407DB070* pRep)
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
extern void* g_000000014166C1A0[];   // 0x000000014166C1A0

struct Callable_00000001407DB070
{
    void** volatile pVtbl;
    void* pObject;
    RefCount_00000001407DB070* pRep;
    long long nField_1;
    long long nField_2;
    long long nField_3;
    long long nField_4;
};

// 0x00000001407DB070
Callable_00000001407DB070* sub_00000001407DB070(const Callable_00000001407DB070* pThis, Callable_00000001407DB070* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    RefCount_00000001407DB070* pRep = pThis->pRep;
    pWhere->pRep = pRep;
    if (pRep && !IncrementIfNonZero_00000001407DB070(pRep))
        pWhere->pObject = 0;
    pWhere->nField_1 = pThis->nField_1;
    pWhere->nField_2 = pThis->nField_2;
    pWhere->nField_3 = pThis->nField_3;
    pWhere->nField_4 = pThis->nField_4;
    pWhere->pVtbl = g_000000014166C1A0;
    return pWhere;
}
