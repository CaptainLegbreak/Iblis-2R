// Source/D2Game/Skills/SkilPal.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt35_Vengeance (1.14d 0x005CFE10, Source/D2Game/SKILLS/SkilPal.cpp), with the
// damage record of the verified 0x140564930 (Smite): a melee hit that adds the skill's fire, cold and lightning
// percentages of a weapon damage roll (each raised by its mastery stat 329/331/330), the cold length, and a hit
// class cycling through 0x20/0x30/0x40 with the used skill's first parameter. D2R asserts the used skill, returns 1
// without a target, and inlines the weapon damage roll and DATATBLS_ApplyRatio.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct Game;
struct Record_1400F94C0;
struct D2SeedStrc;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct StatList;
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
    char unk0x08[0x10];
    int nTickCount;
    int dwEnDmgPct;
    int dwFireDamage;
    int dwBurnDamage;
    int dwBurnLen;
    int dwLtngDamage;
    int dwMagDamage;
    int dwColdDamage;
    int dwPoisDamage;
    int dwPoisLen;
    DamageList damageList;                  // 0x40
    int dwColdLen;
    char unk0x11C[0x28];
    int nEffectParam;
    bool bEffectEnabled;
    unsigned char nConvType;
    char unk0x14A[0x2];
    int dwConvPct;
    char unk0x150[0x8];
    DamageCallbackStorage callback;         // 0x158
};

struct Game
{
    char unk0x00[0x106];
    unsigned char tableIndex;                 // 0x106
};

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x15C];
    unsigned short wResultFlags;            // 0x186
    unsigned int dwHitFlags;                // 0x188
    char unk0x18C[0x4];
    unsigned int dwCalc[4];                 // 0x190
    char unk0x1A0[0xAD];
    unsigned char nHitClass;                // 0x24D
};

struct D2SkillStrc
{
    char unk0x00[0x24];
    int nParam1;                            // 0x24
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x24];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    StatList* stats;          // 0x88
    char unk0x90[0x70];
    D2SkillListStrc* pHolder;               // 0x100
    char unk0x108[0xB5];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char tableIndex, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(Game* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
unsigned short SUNITDMG_GetResultFlags(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
// iblis: differs the same object under the type this unit uses
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
int DamageBonus(D2UnitStrc* pUnit, int nArg2, int nArg3, int nMinDamage, int nMaxDamage, int nDamagePercent, int nArg7, unsigned char nSrcDam);   // 0x0000000140394F40
// iblis: differs the same object under the type this unit uses
Record_1400F94C0* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nLayer_StatId, Record_1400F94C0* pItemStatCostTxtRecord);   // 0x0000000140250F10
int sub_00000001402C1610(unsigned char tableIndex, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
int sub_0000000140293A70(unsigned char tableIndex, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140293A70
void sub_000000014039BF90(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor)
    {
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
    return 0;
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    Record_1400F94C0* pItemStatCostTxtRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return GetTotal(stats, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

int SKILLS_RollWeaponPhysicalDamage(D2UnitStrc* pUnit);   // 0x0000000140480940

inline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pList)
{
    return pList ? pList->pUsedSkill : nullptr;
}

inline D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SKILLS_GetUsedSkillFromSkillList(pUnit->pHolder);
}

inline D2UnitStrc* SUNIT_GetTargetUnit(Game* pGame, D2UnitStrc* pUnit)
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

// 0x0000000140480BE0
int SKILLS_SrvSt35_Vengeance(Game* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->tableIndex, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);

    if (!pSkill)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(0x1u)) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        damage.nTickCount = DamageBonus(pUnit, 1, 0, 0, 0, 0, 0, pSkillsTxtRecord->nHitClass);
        damage.dwHitFlags = 1;
        damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
        damage.dwHitFlags = pSkillsTxtRecord->dwHitFlags | 1;

        const int nDamage = SKILLS_RollWeaponPhysicalDamage(pUnit);

        int nPercent = sub_00000001402C1610(pGame->tableIndex, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 329, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwFireDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        nPercent = sub_00000001402C1610(pGame->tableIndex, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 331, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwColdDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        nPercent = sub_00000001402C1610(pGame->tableIndex, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
        if (nPercent)
        {
            const int nMastery = STATLIST_UnitGetStatValue(pUnit, 330, 0);
            if (nMastery)
            {
                nPercent += DATATBLS_ApplyRatio(nPercent, nMastery, 100);
            }
        }
        damage.dwLtngDamage += DATATBLS_ApplyRatio(nDamage, nPercent, 100);

        damage.dwColdLen += sub_0000000140293A70(pGame->tableIndex, pUnit, nSkillId, nSkillLevel);

        const int nParameter = pSkill->nParam1;
        switch (nParameter)
        {
        case 0:
            damage.nEffectParam = 32;
            break;
        case 1:
            damage.nEffectParam = 48;
            break;
        case 2:
            damage.nEffectParam = 64;
            break;
        }
        pSkill->nParam1 = (nParameter + 1) % 3;
    }

    sub_000000014039BF90(pGame, pUnit, pTarget, &damage, 0x80);
    return 1;
}
