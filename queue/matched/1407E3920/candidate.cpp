extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Payload_14025D300
{
    void* aData[0xB8 / 8];

    Payload_14025D300(Payload_14025D300&& other);   // 0x000000014025D300
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C568[];   // 0x000000014166C568

struct RefCount_1407E3920
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407E3920(RefCount_1407E3920* pRep)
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

struct Bound_1407E3920
{
    Payload_14025D300 tPayload;             // 0x00
    int nValue;                             // 0xB8
    void* pObject;                          // 0xC0
    RefCount_1407E3920* pRep;               // 0xC8
    int nFlags;                             // 0xD0
    void* pOwned;                           // 0xD8
};
struct Event1407E3920
{
    void** pVTable;                         // 0x00
    Bound_1407E3920 tBound;                 // 0x08
};

__forceinline void MoveBound_1407E3920(Bound_1407E3920* pTo, Bound_1407E3920* pFrom)
{
    new (&pTo->tPayload) Payload_14025D300(static_cast<Payload_14025D300&&>(pFrom->tPayload));
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1407E3920* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1407E3920(pRep))
        pTo->pObject = 0;
    pTo->nFlags = pFrom->nFlags;
    pTo->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
}

// Constructor from the bound values: moves the payload, copies the value, locks the weak pointer into a strong one, copies the flags, takes over the owned pointer and sets the final vtable.
// 0x00000001407E3920
Event1407E3920* sub_00000001407E3920(Event1407E3920* pEvent, Bound_1407E3920* pSource)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pSource]() mutable -> Event1407E3920*
    {
        auto& pSource2 = pSource;
        pEvent->pVTable = g_000000014162B7F8;
        MoveBound_1407E3920(&pEvent->tBound, pSource2);
        pEvent->pVTable = g_000000014166C568;
        return pEvent;
    }();
}
