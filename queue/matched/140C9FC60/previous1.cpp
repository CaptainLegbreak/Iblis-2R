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
extern void* g_00000001417935F0[];   // 0x00000001417935F0

struct RefCount_140C9FC60
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140C9FC60(RefCount_140C9FC60* pRep)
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

struct Bound_140C9FC60
{
    Payload_1402A5F60 tPayload;             // 0x00
    void* pObject;                          // 0xB8
    RefCount_140C9FC60* pRep;               // 0xC0
    bool bFlag;                             // 0xC8
};
struct Event140C9FC60
{
    void** pVTable;                         // 0x00
    Bound_140C9FC60 tBound;                 // 0x08
};

__forceinline void CopyBound_140C9FC60(Bound_140C9FC60* pTo, const Bound_140C9FC60* pFrom)
{
    new (&pTo->tPayload) Payload_1402A5F60(pFrom->tPayload);
    pTo->pObject = pFrom->pObject;
    RefCount_140C9FC60* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_140C9FC60(pRep))
        pTo->pObject = 0;
    pTo->bFlag = pFrom->bFlag;
}

// Copies the callable into pWhere: the payload, then locks the weak pointer into a strong one, copies a flag, then sets the final vtable.
// 0x0000000140C9FC60
Event140C9FC60* sub_0000000140C9FC60(const Event140C9FC60* pThis, Event140C9FC60* pWhere)
{
    const Bound_140C9FC60* pFrom = &pThis->tBound;
    pWhere->pVTable = g_0000000141717548;
    CopyBound_140C9FC60(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001417935F0;
    return pWhere;
}
