extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedExchangeAdd(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1408548B0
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
extern void* g_0000000141759770[];   // 0x0000000141759770

struct RefCount_1408548B0
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1408548B0(RefCount_1408548B0* pRep)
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

struct Bound_1408548B0
{
    Shared_1408548B0* pShared;              // 0x00
    Payload_1402A5F60 tPayload;             // 0x08
    unsigned long long nValue;              // 0xC0
    void* pObject;                          // 0xC8
    RefCount_1408548B0* pRep;               // 0xD0
};
struct Event1408548B0
{
    void** pVTable;                         // 0x00
    Bound_1408548B0 tBound;                 // 0x08
};

__forceinline void CopyBound_1408548B0(Bound_1408548B0* pTo, const Bound_1408548B0* pFrom)
{
    Shared_1408548B0* pShared = pFrom->pShared;
    pTo->pShared = pShared;
    if (pShared)
        _InterlockedExchangeAdd(&pShared->nRefs, 1);
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1408548B0* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1408548B0(pRep))
        pTo->pObject = 0;
}

// Copies the callable into pWhere: adds a reference to the shared object, copies the payload and value, then locks the weak pointer into a strong one and sets the final vtable.
// 0x00000001408548B0
Event1408548B0* sub_00000001408548B0(const Event1408548B0* pThis, Event1408548B0* pWhere)
{
    pWhere->pVTable = g_0000000141717548;
    CopyBound_1408548B0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVTable = g_0000000141759770;
    return pWhere;
}
