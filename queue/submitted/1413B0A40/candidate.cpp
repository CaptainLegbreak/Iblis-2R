extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418036F8[];   // 0x00000001418036F8

struct RefCount_1413B0A40
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1413B0A40(RefCount_1413B0A40* pRep)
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

struct Bound_1413B0A40
{
    unsigned long long aFirst[5];           // 0x00  string: data 0x00, length 0x08
    unsigned long long aSecond[5];          // 0x28  string: data 0x28, length 0x30
    unsigned long long nValue;              // 0x50
    void* pObject;                          // 0x58
    RefCount_1413B0A40* pRep;               // 0x60
    unsigned long long nTail;               // 0x68
};
struct Event1413B0A40
{
    void** pVTable;                         // 0x00
    Bound_1413B0A40 tBound;                 // 0x08
};

__forceinline void CopyBound_1413B0A40(Bound_1413B0A40* pTo, const Bound_1413B0A40* pFrom)
{
    sub_000000014005CDA0(pTo->aFirst, (const void*)pFrom->aFirst[0], pFrom->aFirst[1]);
    sub_000000014005CDA0(pTo->aSecond, (const void*)pFrom->aSecond[0], pFrom->aSecond[1]);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1413B0A40* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1413B0A40(pRep))
        pTo->pObject = 0;
    pTo->nTail = pFrom->nTail;
}

// Copies the callable into pWhere: two texts, a value, the weak pointer locked into a strong one, and a tail value.
// 0x00000001413B0A40
Event1413B0A40* sub_00000001413B0A40(const Event1413B0A40* pThis, Event1413B0A40* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_1413B0A40(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_00000001418036F8;
    return pWhere;
}
