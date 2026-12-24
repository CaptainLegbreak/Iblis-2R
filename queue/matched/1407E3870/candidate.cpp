#include <new>
#include <intrin.h>


struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};
typedef unsigned long long size_t;
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C5E8[];   // 0x000000014166C5E8

struct RefCount_1407E3870
{
    void** pVtbl;
    volatile long nUses;
    long nWeaks;
};

inline bool IncrementIfNonZero_1407E3870(RefCount_1407E3870* pRep)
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

struct Bound_1407E3870
{
    void* pOwned;                           // 0x00
    Payload_14025E210 tPayload;             // 0x08
    unsigned long long nValue;              // 0xC0
    void* pObject;                          // 0xC8
    RefCount_1407E3870* pRep;               // 0xD0
};
struct Event1407E3870
{
    void** pVTable;                         // 0x00
    Bound_1407E3870 tBound;                 // 0x08
};

__forceinline void MoveBound_1407E3870(Bound_1407E3870* pTo, Bound_1407E3870* pFrom)
{
    pTo->pOwned = pFrom->pOwned;
    pFrom->pOwned = 0;
    new (&pTo->tPayload) Payload_14025E210(pFrom->tPayload);
    pTo->nValue = pFrom->nValue;
    pTo->pObject = pFrom->pObject;
    RefCount_1407E3870* pRep = pFrom->pRep;
    pTo->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1407E3870(pRep))
        pTo->pObject = 0;
}

// Constructor from the bound values: takes over the owned pointer, copies the payload and value, then locks the weak pointer into a strong one and sets the final vtable.
// 0x00000001407E3870
Event1407E3870* sub_00000001407E3870(Event1407E3870* pEvent, Bound_1407E3870* pSource)
{
    pEvent->pVTable = g_000000014162B7F8;
    MoveBound_1407E3870(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014166C5E8;
    return pEvent;
}
