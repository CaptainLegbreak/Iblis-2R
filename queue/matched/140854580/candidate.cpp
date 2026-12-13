extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140854580
{
    volatile long nRefs;
};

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
extern void* g_0000000141759710[];   // 0x0000000141759710

struct RefCount_140854580
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140854580(RefCount_140854580* pRep)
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

struct Bound_140854580
{
    Payload_1402A5F60 tPayload;             // 0x00
    int nValue;                             // 0xB8
    void* pObject;                          // 0xC0
    RefCount_140854580* pRep;               // 0xC8
    int nFlags;                             // 0xD0
    Shared_140854580* pShared;              // 0xD8
};
struct Event140854580
{
    void** pVTable;                         // 0x00
    Bound_140854580 tBound;                 // 0x08
};

__forceinline void CopyBound_140854580(Bound_140854580* pTo, const Bound_140854580* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_140854580* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_140854580(pRep))
        pTo->pObject = 0;
    pTo->nFlags = pFrom->nFlags;
    Shared_140854580* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
}

// Copies the callable into pWhere: copies the payload and value, locks the weak pointer into a strong one, copies the flags, adds a reference to the shared object and sets the final vtable.
// 0x0000000140854580
Event140854580* sub_0000000140854580(const Event140854580* pThis, Event140854580* pWhere)
{
    const Bound_140854580* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140854580(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_0000000141759710;
    return pWhere;
}
