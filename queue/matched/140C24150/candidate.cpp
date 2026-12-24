#include <new>
#include <intrin.h>


struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A6088[];   // 0x00000001416A6088

struct RefCount_140C24150
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_140C24150(RefCount_140C24150* pRep)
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

struct Bound_140C24150
{
    Payload_14025E210 tPayload;             // 0x00
    void* pObject;                          // 0xB8
    RefCount_140C24150* pRep;               // 0xC0
    bool bFlag;                             // 0xC8
};
struct Event140C24150
{
    void** pVTable;                         // 0x00
    Bound_140C24150 tBound;                 // 0x08
};

__forceinline void CopyBound_140C24150(Bound_140C24150* pTo, const Bound_140C24150* pFrom)
{
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    pTo->pObject = pFrom->pObject;
    RefCount_140C24150* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_140C24150(pRep))
        pTo->pObject = 0;
    pTo->bFlag = pFrom->bFlag;
}

// Copies the callable into pWhere: the payload, then locks the weak pointer into a strong one, copies a flag, then sets the final vtable.
// 0x0000000140C24150
Event140C24150* sub_0000000140C24150(const Event140C24150* pThis, Event140C24150* pWhere)
{
    const Bound_140C24150* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140C24150(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A6088;
    return pWhere;
}
