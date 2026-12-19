extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141759770[];   // 0x0000000141759770

struct RefCount_140854A20
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140854A20(RefCount_140854A20* pRep)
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

struct Bound_140854A20
{
    void* pOwned;                           // 0x00
    Payload_1402A5F60 tPayload;             // 0x08
    unsigned long long nValue;              // 0xC0
    void* pObject;                          // 0xC8
    RefCount_140854A20* pRep;               // 0xD0
};
struct Event140854A20
{
    void** pVTable;                         // 0x00
    Bound_140854A20 tBound;                 // 0x08
};

__forceinline void MoveBound_140854A20(Bound_140854A20* pTo, Bound_140854A20* pFrom)
{
    pTo->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_140854A20* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_140854A20(pRep))
        pTo->pObject = 0;
}

// Constructor from the bound values: takes over the owned pointer, copies the payload and value, then locks the weak pointer into a strong one and sets the final vtable.
// 0x0000000140854A20
Event140854A20* sub_0000000140854A20(Event140854A20* pEvent, Bound_140854A20* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    MoveBound_140854A20(&pEvent->tBound, pSource);
    pEvent->pVTable = g_0000000141759770;
    return pEvent;
}
