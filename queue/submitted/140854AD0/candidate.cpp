extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Payload_1402A5050
{
    void* aData[0xB8 / 8];

    Payload_1402A5050(Payload_1402A5050&& other);   // 0x00000001402A5050
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759710[];   // 0x0000000141759710

struct RefCount_140854AD0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140854AD0(RefCount_140854AD0* pRep)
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

struct Bound_140854AD0
{
    Payload_1402A5050 tPayload;             // 0x00
    int nValue;                             // 0xB8
    void* pObject;                          // 0xC0
    RefCount_140854AD0* pRep;               // 0xC8
    int nFlags;                             // 0xD0
    void* pOwned;                           // 0xD8
};
struct Event140854AD0
{
    void** pVTable;                         // 0x00
    Bound_140854AD0 tBound;                 // 0x08
};

__forceinline void MoveBound_140854AD0(Bound_140854AD0* pTo, Bound_140854AD0* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5050(static_cast<Payload_1402A5050&&>(pFrom->tPayload));
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_140854AD0* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_140854AD0(pRep))
        pTo->pObject = 0;
    pTo->nFlags = pFrom->nFlags;
    pTo->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
}

// Constructor from the bound values: moves the payload, copies the value, locks the weak pointer into a strong one, copies the flags, takes over the owned pointer and sets the final vtable.
// 0x0000000140854AD0
Event140854AD0* sub_0000000140854AD0(Event140854AD0* pEvent, Bound_140854AD0* pSource)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, pSource]() mutable -> Event140854AD0*
    {
        auto& pSource2 = pSource;
        pEvent->pVTable = g_0000000141717548;
        MoveBound_140854AD0(&pEvent->tBound, pSource2);
        pEvent->pVTable = g_0000000141759710;
        return pEvent;
    }();
}
