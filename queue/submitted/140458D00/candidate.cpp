// iblis: std:c++17
#include "D2Assert.h"
#include <new>

struct GamePrefix;
struct D2GameStrc;
struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2CombatStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int unk0x04;                            // 0x004
    int dwUnitId;                           // 0x008
    char unk0x0C[0x2C];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0xC8];
    D2CombatStrc* pCombat;                  // 0x108
};
struct D2SkillsTxt
{
    char unk0x000[0x1E0];
    int dwParam_1E0;                        // 0x1E0
    char unk0x1E4[0x69];
    unsigned char nHitClass;                // 0x24D
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int GenericAttack(GamePrefix* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget, D2SkillsTxt const* pSkillsTxt, int nSkillId, int nSkillLevel, int nDamagePct, unsigned char nArg8, bool bArg9);   // 0x000000014046E940
bool Drain(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, bool bKnockback);   // 0x000000014039B150

struct DamageCallbackStorage;
// The callable inside a stored callback; slot 0 stands for the compiler's deleting destructor.
struct DamageCallbackObject
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F330
    virtual void Invoke() = 0;
    virtual void GetLayout() const = 0;
    virtual DamageCallbackObject* CopyTo(DamageCallbackStorage* pWhere) const = 0;
    virtual DamageCallbackObject* MoveTo(DamageCallbackStorage* pWhere) = 0;
    virtual void* GetCallable() = 0;
};

// The skill that a repeated hit belongs to.
struct D2SkillUseStrc
{
    int nSkillId;
    int nSkillLevel;
};

// What a hit does when it lands: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
// The callable of a repeated hit.   vtable 0x0000000141733EA0
struct DamageCallbackRepeatHit : DamageCallbackObject
{
    D2SkillUseStrc tUse;                    // 0x08
    explicit DamageCallbackRepeatHit(D2SkillUseStrc tCaptured) : tUse(tCaptured) {}
    void Invoke() override;   // 0x0000000140459BE0
    void GetLayout() const override;   // 0x000000014006C750
    DamageCallbackObject* CopyTo(DamageCallbackStorage* pWhere) const override;   // 0x0000000140459BC0
    DamageCallbackObject* MoveTo(DamageCallbackStorage* pWhere) override;   // 0x0000000140459BC0
    void* GetCallable() override;   // 0x000000014005F300
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };                                      // 0x00
    unsigned long long nCapture;            // 0x08
    unsigned long long unk0x10[3];          // 0x10

    explicit DamageCallbackStorage(D2SkillUseStrc tCaptured)
    {
        new (this) DamageCallbackRepeatHit(tCaptured);
    }
    __forceinline DamageCallbackObject* GetObject()
    {
        if (bHeap)
            return reinterpret_cast<DamageCallbackObject*>(nWord & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }
    __forceinline void Clear()
    {
        if (DamageCallbackObject* pObject = GetObject())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    __forceinline ~DamageCallbackStorage()
    {
        Clear();
    }
    __forceinline DamageCallbackStorage& operator=(DamageCallbackStorage& tOther)
    {
        if (&tOther != this)
        {
            Clear();
            sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(&tOther));
        }
        return *this;
    }
};

struct D2DamageStrc
{
    char unk0x000[0x158];
    DamageCallbackStorage callback;         // 0x158
};

// A hit waiting for its frame.
struct D2CombatStrc
{
    D2GameStrc* pGame;                      // 0x000
    int dwAttackerType;                     // 0x008
    int dwAttackerId;                       // 0x00C
    int dwDefenderType;                     // 0x010
    int dwDefenderId;                       // 0x014
    D2DamageStrc tDamage;                   // 0x018
    D2CombatStrc* pNext;                    // 0x198
};

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

inline D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pDynamicPath)
{
    if (!pDynamicPath)
        return nullptr;
    return pDynamicPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = PATH_GetTargetUnit(pUnit->pDynamicPath);
    return pTarget != pUnit ? pTarget : nullptr;
}

__forceinline D2DamageStrc* SUNITDMG_FindDamage(D2UnitStrc* pAttacker, D2UnitStrc* pDefender)
{
    for (D2CombatStrc* pCombat = pAttacker->pCombat; pCombat; pCombat = pCombat->pNext)
    {
        if (pCombat->dwAttackerType == pAttacker->dwUnitType && pCombat->dwAttackerId == pAttacker->dwUnitId && pCombat->dwDefenderType == pDefender->dwUnitType && pCombat->dwDefenderId == pDefender->dwUnitId)
            return &pCombat->tDamage;
    }
    return nullptr;
}

// Hits the unit's target several times at once: each hit after the first counts only a share of the damage, lands with its own
// callback and doesn't knock the target back.
// 0x0000000140458D00
bool sub_0000000140458D00(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillsTxt* pSkillsTxt, int nSkillId, int nSkillLevel, int nHits, int nPercent)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return false;
    const unsigned char nSrcDam = pSkillsTxt->nHitClass ? pSkillsTxt->nHitClass : 0x80;
    const unsigned char nNextSrcDam = DATATBLS_ApplyRatio(nPercent, nSrcDam, 100);
    DamageCallbackStorage tCallback(D2SkillUseStrc{ nSkillId, nSkillLevel });
    const int nParam = pSkillsTxt->dwParam_1E0;
    // The capture by value is inferred: it leaves the skill id's argument slot free, where the image saves a register.
    const auto Hit = [=](unsigned char nDam)
    {
        GenericAttack(reinterpret_cast<GamePrefix*>(pGame), pUnit, pTarget, pSkillsTxt, nSkillId, nSkillLevel, 0, nDam, false);
    };
    for (int i = 0; i < nHits; ++i)
    {
        const bool bFirst = i == 0;
        Hit(nParam && bFirst ? nSrcDam : nNextSrcDam);
        if (i)
        {
            if (D2DamageStrc* pDamage = SUNITDMG_FindDamage(pUnit, pTarget))
                pDamage->callback = tCallback;
        }
        Drain(pGame, pUnit, pTarget, 0, bFirst);
    }
    return true;
}
