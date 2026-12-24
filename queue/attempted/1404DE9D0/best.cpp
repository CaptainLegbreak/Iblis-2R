// 0x00000001404DE9D0  work out the unit's flags (players: from the item in hand, 8 for class 7 without one;
// others: sub_1404DE8D0), mask them, and pass them on with a live copy of the shared owner
#include <intrin.h>

struct D2UnitStrc
{
    int dwUnitType;     // 0x00
    int dwClassId;      // 0x04
};
struct Unit_140236970;
struct Inventory;
struct Unit;
struct Shared_1415269A0;
void* sub_0000000140236970(Unit_140236970* pUnit);                                   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* p);                                            // 0x000000014023FBB0
int sub_0000000140255C50(D2UnitStrc* unit);                                          // 0x0000000140255C50
unsigned int sub_00000001404DE8D0(D2UnitStrc* pUnit, unsigned short nKind);          // 0x00000001404DE8D0
extern Shared_1415269A0* g_0000000141D27708;                                         // 0x0000000141D27708

struct RefCount_1404DE9D0
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    long volatile nUses;     // 0x08
    long volatile nWeaks;    // 0x0C
};

struct Shared_1404DE9D0
{
    void* pObject;
    RefCount_1404DE9D0* pRep;
};

void sub_0000000140512200(Shared_1404DE9D0* pOwner, Shared_1415269A0** ppTarget, unsigned int nFlags);   // 0x0000000140512200

inline bool IncrefNz_1404DE9D0(RefCount_1404DE9D0* pRep)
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

inline void Decref_1404DE9D0(Shared_1404DE9D0* pOwner)
{
    RefCount_1404DE9D0* pCount = pOwner->pRep;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
}

// 0x00000001404DE9D0
void sub_00000001404DE9D0(void* pThis, Shared_1404DE9D0* pOwner, D2UnitStrc* pUnit, unsigned int nMask, unsigned short nKind)
{
    unsigned int nFlags;
    if (pUnit && pUnit->dwUnitType == 0)
    {
        nFlags = 0;
        void* pInventory = sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit));
        if (pInventory && sub_000000014023FBB0(reinterpret_cast<Inventory*>(pInventory)))
        {
            nFlags = sub_0000000140255C50(pUnit);
            if (!nFlags)
                nFlags = pUnit->dwClassId == 7 ? 8 : 0;
        }
    }
    else
    {
        nFlags = sub_00000001404DE8D0(pUnit, nKind);
    }
    nFlags &= nMask;
    Shared_1404DE9D0 tCopy;
    tCopy.pObject = pOwner->pObject;
    tCopy.pRep = pOwner->pRep;
    if (tCopy.pRep && !IncrefNz_1404DE9D0(tCopy.pRep))
        tCopy.pObject = 0;
    sub_0000000140512200(&tCopy, &g_0000000141D27708, nFlags);
    Decref_1404DE9D0(pOwner);
}
