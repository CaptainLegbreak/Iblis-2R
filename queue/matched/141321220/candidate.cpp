extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141716838[];   // 0x0000000141716838

struct RefCount_141321220
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_141321220(RefCount_141321220* pRep)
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

struct Bound_141321220
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long nValue;              // 0x50
    void* pObject;                          // 0x58
    RefCount_141321220* pRep;               // 0x60
    unsigned long long nTail;               // 0x68
};
struct Event141321220
{
    void** pVTable;                         // 0x00
    Bound_141321220 tBound;                 // 0x08
};

__forceinline void CopyBound_141321220(Bound_141321220* pTo, const Bound_141321220* pFrom)
{
    sub_000000014005CDB0(pTo->aFirst, (const void*)pFrom->aFirst[0], pFrom->aFirst[1]);
    sub_000000014005CDB0(pTo->aSecond, (const void*)pFrom->aSecond[0], pFrom->aSecond[1]);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_141321220* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_141321220(pRep))
        pTo->pObject = 0;
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: two texts, a value, the weak pointer locked into a strong one, and a tail value.
// 0x0000000141321220
Event141321220* sub_0000000141321220(const Event141321220* pThis, Event141321220* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_141321220(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_0000000141716838;
    return pWhere;
}
