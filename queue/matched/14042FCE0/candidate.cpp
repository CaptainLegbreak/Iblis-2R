#include "D2Assert.h"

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
    unsigned int dwHitFlags;                // 0x00
    unsigned short wResultFlags;            // 0x04
    unsigned short wExtra;                  // 0x06
    int aDamage[14];                        // 0x08
    DamageList damageList;                  // 0x40
    int aOtherFields[16];                   // 0x118
    DamageCallbackStorage callback;         // 0x158
};

struct D2UnitStrc;
struct UnitEvent;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
    AiCommand* pCurrentCommand;             // 0x50
    char unk0x58[0x8];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
};
struct D2MonsterDataStrc
{
    void* pMonStatsTxt;                     // 0x00
    char unk0x08[0x30];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
};
struct D2UsedSkillStrc
{
    char unk0x00[0x24];
    int nParam;                             // 0x24
    char unk0x28[0x4];
    int nTargetType;                        // 0x2C
    int nTargetId;                          // 0x30
};
struct D2SkillListStrc
{
    char unk0x00[0x18];
    D2UsedSkillStrc* pUsedSkill;            // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char unk0x40[0xC];
    int n4C;                       // 0x4C
    int n50;                         // 0x50
    char unk0x54[0x10];
    int nFrameCountPrecise;                    // 0x64
    char unk0x68[0x20];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x18];
    UnitEvent* pLinkedUnits;                // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) % static_cast<unsigned int>(nMax);
    return static_cast<unsigned int>(SEED_RollRandomNumber(pSeed)) & (nMax - 1);
}

struct StatList;
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

struct Object_1401B5340;
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

__forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (nDivisor) { 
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
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor; } return 0;
}

struct Unit;
struct Damage_140369EF0;
struct Record_1401B7560
{
    char unk0x00[0x190];
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0x18];
    int nSequenceStart;                     // 0x1B8
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
int UNITS_IsInMeleeRange(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int SKILLS_GetMinPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bMastery);   // 0x000000014024BF80
int SKILLS_GetMaxPhysDamage(unsigned char nVersion, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bMastery);   // 0x000000014024C1C0
int sub_000000014024CAB0(unsigned char nVersion, Object_1401B5340* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014024CAB0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
void STATLIST_SetUnitStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0
void D2GAME_RollPhysicalDamage(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x000000014036A060
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014034D310
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014034EBA0

inline D2UsedSkillStrc* SKILLS_GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pUsedSkill;
}

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

inline void UNITS_SetAnimationFrame(D2UnitStrc* pUnit, int nFrame)
{
    pUnit->n4C &= 0xFF;
    pUnit->n4C += nFrame << 8;
    pUnit->n50 = pUnit->n4C;
}

inline int UNITS_GetFrameCount(const D2UnitStrc* pUnit)
{
    return pUnit->nFrameCountPrecise >> 8;
}

inline void UNITS_SetFrameCount(D2UnitStrc* pUnit, int nFrames)
{
    pUnit->nFrameCountPrecise = nFrames * 256;
}

// One strike of a sequence at the target that the skill keeps: it heals the unit by a part of the damage, and starts the sequence again while strikes are left.
// 0x000000014042FCE0
int sub_000000014042FCE0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    D2UsedSkillStrc* pUsedSkill = SKILLS_GetUsedSkill(pUnit);
    if (!pUsedSkill)
        return 0;
    D2UnitStrc* pTarget = sub_000000014032BC80(pGame, pUsedSkill->nTargetType, pUsedSkill->nTargetId);
    if (!pTarget)
        return 0;
    if (!UNITS_IsInMeleeRange(pUnit, pTarget, 0, nullptr))
        return 0;
    int nParam = pUsedSkill->nParam;
    long long bHit = 0;
    D2DamageStrc tDamage = {};
    
    if (UNITS_GetSeed(pUnit))
    {
        const int nMinDamage = SKILLS_GetMinPhysDamage(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel, 1) >> 8;
        const int nMaxDamage = SKILLS_GetMaxPhysDamage(pGame->nItemsTxtVersion, pUnit, nSkillId, nSkillLevel, 1) >> 8;
        D2GAME_RollPhysicalDamage(pUnit, &tDamage, nSkillId, nSkillLevel);
        sub_0000000140369EF0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_140369EF0*>(&tDamage), nSkillId, nSkillLevel);
        
        tDamage.aDamage[12] = 2 * (nMinDamage + SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage));
        tDamage.aDamage[13] = sub_000000014024CAB0(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), nSkillId, nSkillLevel);
        tDamage.aOtherFields[3] = (nMinDamage << 8) + (SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage) << 8);
        tDamage.aOtherFields[4] = (nMinDamage << 8) + (SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nMaxDamage - nMinDamage) << 8);
        tDamage.wResultFlags = 1;
        const int nPercent = SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[2], nSkillId, nSkillLevel);
        const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0) + DATATBLS_ApplyRatio(tDamage.aDamage[4], nPercent, 100);
        STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pUnit), 6, D2_Min(nLife, STATLIST_GetMaxLifeFromUnit(pUnit)), 0);
        SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &tDamage);
        if (!STATLIST_UnitGetStatValue(pTarget, 6, 0))
            tDamage.wResultFlags |= 2;
        bHit = 1;
        SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &tDamage);
        --nParam;
        if (nParam > 0)
        {
            pUsedSkill->nParam = nParam;
            UNITS_SetAnimationFrame(pUnit, pSkillsTxt->nSequenceStart);
            UNITS_SetFrameCount(pUnit, UNITS_GetFrameCount(pUnit) + 1);
        }
    }
    return bHit;
}
