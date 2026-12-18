// 0x000000014048B7A0  D2Game\src\Game\Event.cpp
// D2R: deletes the unit's timers of one event type (not 14) for which a blz::function predicate, given the timer's
// three custom values (+0x18, +0x1C, +0x20), returns true; each timer must belong to the unit (line 384). The
// D2R relative of 1.14d's EVENTS_DeleteByType / EVENT_DeleteTimersByCallback (Iblis-Codex Event.cpp).
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;

struct D2EventTimerStrc
{
    unsigned char nEventType;                          // +0x00
    char _unk0x01[0x1];
    unsigned short nFlags;                             // +0x02
    int nUnitType;                                     // +0x04
    D2UnitStrc* pUnit;                                 // +0x08
    char _unk0x10[0x4];
    int nExpireFrame;                                  // +0x14
    int nEventCustomId;                                // +0x18
    int nEventCustomParam;                             // +0x1C
    int nEventCustomValue;                             // +0x20
    char _unk0x24[0x4];
    D2EventTimerStrc* pNextFreeEventTimer;             // +0x28
    D2EventTimerStrc* pPreviousQueuedTimer;            // +0x30
    D2EventTimerStrc* pNext;                           // +0x38
    D2EventTimerStrc* pPrevious;                       // +0x40
};

D2EventTimerStrc* sub_000000014048FE50(D2UnitStrc* pUnit);   // 0x000000014048FE50
void sub_000000014048CC10(D2GameStrc* pGame, D2EventTimerStrc* pTimer);   // 0x000000014048CC10

// the predicate's type-erased callable (blz func_poly.h): slot 0 destroys, slot 1 invokes
class D2EventTimerPredicateCallable
{
public:
    virtual void Destroy(bool bFree);                                          // +0x00
    virtual bool Invoke(int* pCustomId, int* pCustomParam, int* pCustomValue); // +0x08
};

struct D2EventTimerPredicate
{
    unsigned long long nTaggedObject;
    unsigned char aInlineData[0x20];

    __forceinline D2EventTimerPredicateCallable* GetObject() const
    {
        if (static_cast<unsigned char>(nTaggedObject) & 1)
            return reinterpret_cast<D2EventTimerPredicateCallable*>(nTaggedObject & ~1ull);
        return reinterpret_cast<D2EventTimerPredicateCallable*>(const_cast<D2EventTimerPredicate*>(this));
    }

    __forceinline bool operator()(int nCustomId, int nCustomParam, int nCustomValue) const
    {
        return GetObject()->Invoke(&nCustomId, &nCustomParam, &nCustomValue);
    }
};

// 0x000000014048B7A0
void sub_000000014048B7A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, const D2EventTimerPredicate* pPredicate)
{
#line 379 "D2Game\\src\\Game\\Event.cpp"
    D2_ASSERT(nEventType != 14);

    D2EventTimerStrc* pTimer = sub_000000014048FE50(pUnit);
    while (pTimer)
    {
        D2EventTimerStrc* pNext = pTimer->pNext;
#line 384 "D2Game\\src\\Game\\Event.cpp"
        D2_ASSERT(pTimer->pUnit == pUnit);
        if (pTimer->nEventType == nEventType && (*pPredicate)(pTimer->nEventCustomId, pTimer->nEventCustomParam, pTimer->nEventCustomValue))
        {
            sub_000000014048CC10(pGame, pTimer);
        }

        pTimer = pNext;
    }
}
