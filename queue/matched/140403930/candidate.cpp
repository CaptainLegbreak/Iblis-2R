// D2Game\src\Skills\SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt27_DragonTail (1.14d, Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT), on
// the verified D2R strikes' damage record (0x140558590): D2R first sets the skill's delay (+0x1C4) and refreshes
// the unit's events; with no target the skill still counts as done. A skill whose +0x1D4 is 1 always hits once the
// used skill's 0x14033AA70 value reaches its +0x22F; otherwise the record's always-hit flag decides. A hit fills
// the kick damage (0x140573AF0) and the combat is allocated with the skill's SrcDam (or 0x80).

// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2DynamicPathStrc;
struct Game;
struct Record_1400DD5D0;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2SkillsTxt;
struct StatList;
struct Object_1401B5340;
struct Record_14024BD10;

struct D2DamageStrc;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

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
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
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
            DamageAllocator* const pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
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

struct D2SkillsTxt
{
    char unk0x00[0x29];
    unsigned char nFlags29;                 // 0x29
    char unk0x2A[0x19A];
    int n1C4;                               // 0x1C4
    char unk0x1C8[0xC];
    int n1D4;                               // 0x1D4
    char unk0x1D8[0x57];
    unsigned char n22F;                     // 0x22F
    char unk0x230[0x1D];
    unsigned char nHitClass;                // 0x24D
};

struct Object_1401B5340
{
    unsigned int dwUnitType;                // 0x00
    char unk0x04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    StatList* pStatListEx;          // 0x88
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0xB5];
    unsigned char nType;                    // 0x1BD
};

struct D2DynamicPathStrc
{
    char unk0x00[0x70];
    Object_1401B5340* pTargetUnit;                // 0x70
};

struct Record_14024BD10
{
    char unk0x00[0x240];
    int nBase;                              // 0x240
    int nPerLevel;                          // 0x244
    int nCalc;                              // 0x248
};

struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};

const D2SkillsTxt* sub_0000000140067390(unsigned char nDataSet, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
void sub_000000014036A9E0(Object_1401B5340* pUnit, int nDelay, int nSkillId);   // 0x000000014036A9E0
void RefreshEvents(Game* pGame, Object_1401B5340* pUnit, int nArg3, int nArg4);   // 0x000000014032DF20
// iblis: differs the same object under the type this unit uses
void sub_000000014032D070(Game* pGame, Object_1401B5340* pUnit);   // 0x000000014032D070
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nValue, int nId, int nArg);   // 0x000000014028D240
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nDataFlag, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nLayer_StatId, Record_1400DD5D0* pItemStatCostTxtRecord);   // 0x000000014020BB70
int sub_000000014024A830(Object_1401B5340* pUnit);   // 0x000000014024A830
unsigned short SUNITDMG_GetResultFlags(Game* pGame, Object_1401B5340* pAttacker, Object_1401B5340* pDefender, int nStatValue, bool bAlwaysHit, int nRangeOffset);   // 0x00000001403507F0
// iblis: differs the same object under the type this unit uses
void sub_0000000140400380(Game* pGame, D2DamageStrc* pDamage, Object_1401B5340* pUnit, Object_1401B5340* pTarget, int nSkillId, int nSkillLevel);   // 0x0000000140400380
void sub_0000000140350A70(Game* pGame, Object_1401B5340* pAttacker, Object_1401B5340* pDefender, D2DamageStrc* pDamage, unsigned char nSrcDam);   // 0x0000000140350A70
// iblis: differs the same object under the type this unit uses

inline int SKILLS_GetSkillsTxt1C4(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->n1C4;
}

inline Object_1401B5340* SUNIT_GetTargetUnit(Game* pGame, Object_1401B5340* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    Object_1401B5340* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline int SKILLS_GetToHitFactor(Object_1401B5340* pUnit, int nId, int nLevel)
{
    unsigned char nVersion;
    if (!pUnit)
        nVersion = 0;
    else
        nVersion = pUnit->nType;
    Record_14024BD10* pRecord = (Record_14024BD10*)sub_0000000140067390(nVersion, nId);
    if (!pRecord)
        return 0;
    if (nLevel <= 0)
        return 0;
    if (pRecord->nCalc != -1)
        return sub_000000014028D240(nVersion, pUnit, pRecord->nCalc, nId, nLevel);
    return pRecord->nBase + (nLevel - 1) * pRecord->nPerLevel;
}

inline int STATLIST_UnitGetStatValue(Object_1401B5340* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatListEx = pUnit->pStatListEx;
    if (!pStatListEx)
        return 0;
    Record_1400DD5D0* pItemStatCostTxtRecord = sub_00000001400DD5D0(pUnit->nType, nStatId);
    if (!pItemStatCostTxtRecord)
        return 0;
    return sub_000000014020BB70(pStatListEx, (nStatId << 16) + nLayer, pItemStatCostTxtRecord);
}

// 0x0000000140403930
int SKILLS_SrvSt27_DragonTail(Game* pGame, Object_1401B5340* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    sub_000000014036A9E0(pUnit, SKILLS_GetSkillsTxt1C4(pGame->nDataSet, nSkillId), nSkillId);
    RefreshEvents(pGame, pUnit, 0, 0);

    Object_1401B5340* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 1;
    }

    int nToHit = STATLIST_UnitGetStatValue(pUnit, 0x145, 0);
    nToHit += SKILLS_GetToHitFactor(pUnit, nSkillId, nSkillLevel);
    bool bAlwaysHit = (pSkillsTxtRecord->nFlags29 & static_cast<unsigned char>(0x1u)) != 0;
    if (pSkillsTxtRecord->n1D4 == 1)
    {
        bAlwaysHit = sub_000000014024A830(pUnit) >= pSkillsTxtRecord->n22F;
    }

    D2DamageStrc damage = {};
    damage.wResultFlags = SUNITDMG_GetResultFlags(pGame, pUnit, pTarget, nToHit, bAlwaysHit, 0);
    if (damage.wResultFlags & 1)
    {
        sub_0000000140400380(pGame, &damage, pUnit, pTarget, nSkillId, nSkillLevel);

        unsigned char nSrcDam = pSkillsTxtRecord->nHitClass;
        if (!nSrcDam)
        {
            nSrcDam = 0x80;
        }

        sub_0000000140350A70(pGame, pUnit, pTarget, &damage, nSrcDam);
    }

    return 1;
}
