extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417162C0[];   // 0x00000001417162C0

struct RefCount_14131D950
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_14131D950(RefCount_14131D950* pRep)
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

struct Bound_14131D950
{
    Payload_1412F4B00 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* pObject;                          // 0x28
    RefCount_14131D950* pRep;               // 0x30
};
struct Event14131D950
{
    void** pVTable;                         // 0x00
    Bound_14131D950 tBound;                 // 0x08
};

__forceinline void CopyBound_14131D950(Bound_14131D950* pTo, const Bound_14131D950* pFrom)
{
    new (&pTo->tPayload) Payload_1412F4B00(pFrom->tPayload);
    pTo->pObject = pFrom->pObject;
    RefCount_14131D950* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_14131D950(pRep))
        pTo->pObject = 0;
}

// Constructor from the bound values: copies the payload, then locks the weak pointer into a strong one, then sets the final vtable.
// 0x000000014131D950
Event14131D950* sub_000000014131D950(Event14131D950* pEvent, const Bound_14131D950* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    CopyBound_14131D950(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001417162C0;
    return pEvent;
}
