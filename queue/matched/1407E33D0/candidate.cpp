extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1407E33D0
{
    volatile long nRefs;
};

struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C568[];   // 0x000000014166C568

struct RefCount_1407E33D0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407E33D0(RefCount_1407E33D0* pRep)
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

struct Bound_1407E33D0
{
    Payload_14025E210 tPayload;             // 0x00
    int nValue;                             // 0xB8
    void* pObject;                          // 0xC0
    RefCount_1407E33D0* pRep;               // 0xC8
    int nFlags;                             // 0xD0
    Shared_1407E33D0* pShared;              // 0xD8
};
struct Event1407E33D0
{
    void** pVTable;                         // 0x00
    Bound_1407E33D0 tBound;                 // 0x08
};

__forceinline void CopyBound_1407E33D0(Bound_1407E33D0* pTo, const Bound_1407E33D0* pFrom)
{
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1407E33D0* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1407E33D0(pRep))
        pTo->pObject = 0;
    pTo->nFlags = pFrom->nFlags;
    Shared_1407E33D0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
}

// Copies the callable into pWhere: copies the payload and value, locks the weak pointer into a strong one, copies the flags, adds a reference to the shared object and sets the final vtable.
// 0x00000001407E33D0
Event1407E33D0* sub_00000001407E33D0(const Event1407E33D0* pThis, Event1407E33D0* pWhere)
{
    const Bound_1407E33D0* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_1407E33D0(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_000000014166C568;
    return pWhere;
}
