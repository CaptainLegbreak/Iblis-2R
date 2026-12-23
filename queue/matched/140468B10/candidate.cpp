// Adapted from Iblis-Codex SKILLS_SrvDo122_Hunger (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT), after
// the verified D2R SuckBlood (0x1405877E0): a connecting bite adds dwCalc[0] percent damage and dwCalc[1]/[2] life and
// mana leech. D2R hands the record to the combat and the hit frame whether or not it connected.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct GamePrefix;
struct D2SkillsTxt;
struct D2UnitStrc;

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];    // 0x00
        unsigned long long nTaggedObject;   // 0x00
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();                 // 0x00
    void (*pfFree)(DamageAllocator*, void*); // 0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;   // 0x00
};

struct DamageListEntry { int aWords[3]; };

struct DamageList
{
    DamageListEntry* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0xC0];                     // 0x18

    __forceinline DamageList() : pData(reinterpret_cast<DamageListEntry*>(aInline)), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140BB4BD0());
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList0[4];
    int nTickCount;
    char unk0x1C[0x24];
    DamageList damageList;                  // 0x40
    int aFieldsAfterList0[2];
    int nField0120;
    int nField0124;
    int aFieldsAfterList1[7];
    int nEffectParam;
    int aFieldsAfterList2[4];
    DamageCallbackStorage callback;         // 0x158
};

struct GamePrefix
{
    char unk0x00[0x106];
    unsigned char version;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    int nEffectParam;                       // 0x18C
    int dwCalc[3];                          // 0x190
    char unk0x19C[0xB1];
    unsigned char nHitClass;                // 0x24D
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                   // 0x124
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char version, int nSkillId);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(GamePrefix* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
// iblis: differs the same object under the type this unit uses
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
unsigned short SUNITDMG_GetResultFlags(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
void sub_00000001403955A0(GamePrefix* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, int nArg5, unsigned char nSrcDam);   // 0x00000001403955A0
// iblis: differs the same object under the type this unit uses
struct Unit;
struct Damage_1403B5C20;
int RollElements(Unit* pUnit, Damage_1403B5C20* pDamage, int nSkill, int nLevel);   // 0x00000001403B5C20
int sub_00000001402C1610(unsigned char version, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
void sub_000000014039BF90(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2DamageStrc* pDamage, unsigned char nFlags);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses
void Drain(GamePrefix* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014039B150

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(GamePrefix* pGame, D2UnitStrc* pUnit)
{
    sub_0000000140378760(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet)
{
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlagEx = pUnit->dwFlagEx;
        if (bSet)
           pUnit->dwFlagEx = dwFlagEx | 0x40;
        else
           pUnit->dwFlagEx = dwFlagEx & ~0x40u;
    }
}

// 0x0000000140468B10
int SKILLS_SrvDo122_Hunger(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->version, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    UNITS_SetUnitFlag40(pUnit, 1);

    D2DamageStrc damage{};
    if (!(pSkillsTxtRecord->wResultFlags & 1))
    {
        damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & 1) != 0, 0);
        if (damage.wResultFlags & 1)
        {
            damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
        }
    }
    else
    {
        damage.wResultFlags = pSkillsTxtRecord->wResultFlags;
    }

    if (damage.wResultFlags & 1)
    {
        damage.dwHitFlags |= 2;
        damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
        damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
        if (pSkillsTxtRecord->nEffectParam)
        {
            damage.nEffectParam = pSkillsTxtRecord->nEffectParam;
        }

        sub_00000001403955A0(pGame, pUnit, pTarget, &damage, 0, pSkillsTxtRecord->nHitClass);
        RollElements((Unit*)pUnit, (Damage_1403B5C20*)&damage, nSkillId, nSkillLevel);
        const int nPercent = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        damage.nTickCount += DATATBLS_ApplyRatio(damage.nTickCount, nPercent, 100);
        const int nLifeLeech = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        const int nManaLeech = sub_00000001402C1610(pGame->version, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
        damage.nField0120 += nLifeLeech;
        damage.nField0124 += nManaLeech;
    }

    sub_000000014039BF90(pGame, pUnit, pTarget, &damage, 0x80);
    Drain(pGame, pUnit, pTarget, 0, true);
    return 1;
}
