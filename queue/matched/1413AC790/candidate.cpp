extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001418031E0[];   // 0x00000001418031E0

struct RefCount_1413AC790
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1413AC790(RefCount_1413AC790* pRep)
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

struct Bound_1413AC790
{
    Payload_1413832F0 tPayload;             // 0x00
    char unk0x10[0x28 - 0x10];
    void* pObject;                          // 0x28
    RefCount_1413AC790* pRep;               // 0x30
};
struct Event1413AC790
{
    void** pVTable;                         // 0x00
    Bound_1413AC790 tBound;                 // 0x08
};

__forceinline void CopyBound_1413AC790(Bound_1413AC790* pTo, const Bound_1413AC790* pFrom)
{
    new (&pTo->tPayload) Payload_1413832F0(pFrom->tPayload);
    pTo->pObject = pFrom->pObject;
    RefCount_1413AC790* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1413AC790(pRep))
        pTo->pObject = 0;
}

// Constructor from the bound values: copies the payload, then locks the weak pointer into a strong one, then sets the final vtable.
// 0x00000001413AC790
Event1413AC790* sub_00000001413AC790(Event1413AC790* pEvent, const Bound_1413AC790* pSource)
{
    pEvent->pVTable = g_0000000141717548;
    CopyBound_1413AC790(&pEvent->tBound, pSource);
    pEvent->pVTable = g_00000001418031E0;
    return pEvent;
}
