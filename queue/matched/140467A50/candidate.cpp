// Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt56_FeralRage_Maul (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO (MIT):
// the shape-shifted strike that rolls its hit, adds dwCalc[0] percent of damage and a converted share when it lands,
// and records on the skill whether it did.

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct Game;
struct D2SkillListStrc;
struct D2SkillStrc;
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
    char unk0x08[0x10];
    int nTickCount;
    int dwEnDmgPct;
    char unk0x20[0x20];
    DamageList damageList;                  // 0x40
    char unk0x118[0x2C];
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
    unsigned char nDataSet;                 // 0x106
};

struct D2SkillStrc
{
    char unk0x00[0x24];
    unsigned char nParam1;                  // 0x24
};

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x166];
    unsigned int dwCalc[4];                 // 0x190
    char unk0x1A0[0xAD];
    unsigned char nHitClass;                // 0x24D
    char unk0x24E[0x36];
    unsigned char nEType;                   // 0x284
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0xC0];
    D2SkillListStrc* pHolder;               // 0x100
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};

const D2SkillsTxt* sub_000000014006CD90(unsigned char nDataSet, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
void sub_0000000140378760(Game* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
unsigned short SUNITDMG_GetResultFlags(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x000000014039BD10
// iblis: differs the same object under the type this unit uses
int SKILLS_GetToHitFactor(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140292CD0
int sub_00000001402C1610(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses
void sub_000000014039BF90(Game* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x000000014039BF90
// iblis: differs the same object under the type this unit uses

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

// 0x0000000140467A50
int SKILLS_SrvSt56_FeralRage_Maul(Game* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nDataSet, nSkillId);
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
        pSkill->nParam1 = 0;
        return 1;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel), (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(0x1u)) != 0, 0);
    if (damage.wResultFlags & 1)
    {
        if (pSkillsTxtRecord->nEType > 0)
        {
            damage.dwConvPct = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nSkillLevel);
            if (damage.dwConvPct > 0)
            {
                damage.nConvType = pSkillsTxtRecord->nEType;
            }
        }

        damage.dwEnDmgPct = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    }

    unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
    if (!nSrcDam)
    {
        nSrcDam = 0x80;
    }

    sub_000000014039BF90(pGame, pUnit, pTarget, &damage, nSrcDam);
    pSkill->nParam1 = (damage.wResultFlags & 1) != 0;
    return 1;
}
