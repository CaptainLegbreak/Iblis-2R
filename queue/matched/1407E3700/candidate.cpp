extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1407E3700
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
extern void* g_000000014166C5E8[];   // 0x000000014166C5E8

struct RefCount_1407E3700
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407E3700(RefCount_1407E3700* pRep)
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

struct Bound_1407E3700
{
    Shared_1407E3700* pShared;              // 0x00
    Payload_14025E210 tPayload;             // 0x08
    unsigned long long nValue;              // 0xC0
    void* pObject;                          // 0xC8
    RefCount_1407E3700* pRep;               // 0xD0
};
struct Event1407E3700
{
    void** pVTable;                         // 0x00
    Bound_1407E3700 tBound;                 // 0x08
};

__forceinline void CopyBound_1407E3700(Bound_1407E3700* pTo, const Bound_1407E3700* pFrom)
{
    Shared_1407E3700* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1407E3700* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1407E3700(pRep))
        pTo->pObject = 0;
}

// Copies the callable into pWhere: adds a reference to the shared object, copies the payload and value, then locks the weak pointer into a strong one and sets the final vtable.
// 0x00000001407E3700
Event1407E3700* sub_00000001407E3700(const Event1407E3700* pThis, Event1407E3700* pWhere)
{
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_1407E3700(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_000000014166C5E8;
    return pWhere;
}
