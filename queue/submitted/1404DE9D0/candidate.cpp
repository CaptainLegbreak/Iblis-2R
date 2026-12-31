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

// A shared reference: a copy holds nothing when the object is already gone.
template <class T> struct SharedRef
{
    T* pObject;                      // 0x00
    RefCount_1404DE9D0* pRefCount;   // 0x08

    SharedRef(const SharedRef& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !AddUse(pRefCount))
            pObject = nullptr;
    }
    ~SharedRef()
    {
        RefCount_1404DE9D0* const p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
    static bool AddUse(RefCount_1404DE9D0* p)
    {
        long nCount = *(long*)&p->nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&p->nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
};
struct Target;
void sub_0000000140512200(SharedRef<Target> tTarget, void* pProperty, int nValue);   // 0x0000000140512200

// The flags of a unit's kind: for a player from the left hand's weapon, for anything else from the tables.
static __forceinline int GetFlags(D2UnitStrc* pUnit, unsigned short nKind)
{
    if (pUnit && pUnit->dwUnitType == 0)
    {
        int nFlags = 0;
        void* pInventory = sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pUnit));
        if (pInventory && sub_000000014023FBB0(reinterpret_cast<Inventory*>(pInventory)))
        {
            nFlags = sub_0000000140255C50(pUnit);
            if (!nFlags)
                nFlags = pUnit->dwClassId == 7 ? 8 : 0;
        }
        return nFlags;
    }
    return sub_00000001404DE8D0(pUnit, nKind);
}

// Sets the property of a unit's kind on the target, limited to the flags in the mask.
// 0x00000001404DE9D0
void sub_00000001404DE9D0(void* pThis, SharedRef<Target> tTarget, D2UnitStrc* pUnit, int nMask, unsigned short nKind)
{
    int nFlags = GetFlags(pUnit, nKind);
    nFlags &= nMask;
    sub_0000000140512200(tTarget, &g_0000000141D27708, nFlags);
}
