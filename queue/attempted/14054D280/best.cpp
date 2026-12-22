// 0x000000014054D280  work out the unit's flags (players: from the item in hand, 8 for class 7 without one;
// others: sub_14054D180), mask them, and pass them on with a live copy of the shared owner
#include <intrin.h>

struct D2UnitStrc
{
    int dwUnitType;     // 0x00
    int dwClassId;      // 0x04
};
struct Unit_14027D6D0;
struct Inventory;
struct Unit;
struct Shared_1415B5120;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);                                   // 0x000000014027D6D0
Unit* sub_0000000140286B70(Inventory* p);                                            // 0x0000000140286B70
int sub_000000014029D970(D2UnitStrc* unit);                                          // 0x000000014029D970
unsigned int sub_000000014054D180(D2UnitStrc* pUnit, unsigned short nKind);          // 0x000000014054D180
extern Shared_1415B5120* g_0000000141E16988;                                         // 0x0000000141E16988

struct RefCount_14054D280
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    long volatile nUses;     // 0x08
    long volatile nWeaks;    // 0x0C
};

struct Shared_14054D280
{
    void* pObject;
    RefCount_14054D280* pRep;
};

void sub_0000000140580C10(Shared_14054D280* pOwner, Shared_1415B5120** ppTarget, unsigned int nFlags);   // 0x0000000140580C10

inline bool IncrefNz_14054D280(RefCount_14054D280* pRep)
{
    long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(const_cast<long*>(&pRep->nUses)));
    while (nCount != 0)
    {
        const long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

inline void Decref_14054D280(Shared_14054D280* pOwner)
{
    RefCount_14054D280* pCount = pOwner->pRep;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
}

// 0x000000014054D280
void sub_000000014054D280(void* pThis, Shared_14054D280* pOwner, D2UnitStrc* pUnit, unsigned int nMask, unsigned short nKind)
{
    unsigned int nFlags;
    if (pUnit && pUnit->dwUnitType == 0)
    {
        nFlags = 0;
        void* pInventory = sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pUnit));
        if (pInventory && sub_0000000140286B70(reinterpret_cast<Inventory*>(pInventory)))
        {
            nFlags = sub_000000014029D970(pUnit);
            if (!nFlags)
                nFlags = pUnit->dwClassId == 7 ? 8 : 0;
        }
    }
    else
    {
        nFlags = sub_000000014054D180(pUnit, nKind);
    }
    nFlags &= nMask;
    Shared_14054D280 tCopy;
    tCopy.pObject = pOwner->pObject;
    tCopy.pRep = pOwner->pRep;
    if (tCopy.pRep && !IncrefNz_14054D280(tCopy.pRep))
        tCopy.pObject = 0;
    sub_0000000140580C10(&tCopy, &g_0000000141E16988, nFlags);
    Decref_14054D280(pOwner);
}
