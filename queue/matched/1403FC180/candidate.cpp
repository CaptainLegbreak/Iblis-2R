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
    char unk0x08[0x12];
    unsigned short nTypeFlags;              // 0x1A
    char unk0x1C[0x1C];
    D2AiControlStrc* pAiControl;            // 0x38
    D2PathInfoStrc* pPathInfo;              // 0x40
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
    char unk0x40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0x22];
    short nSoundId;                         // 0x0B2
    char unk0xB4[0x4];
    D2UnitStrc* pSoundSync;                   // 0x0B8
    char unk0xC0[0x64];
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

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070

inline D2UnitStrc* PATH_GetTarget(D2DynamicPathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = PATH_GetTarget(pUnit->pDynamicPath);
    if (pTarget == pUnit)
        return nullptr;
    return pTarget;
}

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline bool DUNGEON_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    default:
        return false;
    }
}

__forceinline bool UNITS_IsInTown(D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    int bInTown = 0;
    if (pRoom)
        bInTown = DUNGEON_IsTownLevel(pRoom->data->pLevel->nLevelId);
    return bInTown;
}

struct Record_1401B7560
{
    char unk0x00[0x190];
    int nCalc0x190[4];                      // 0x190
};
struct Object_1401B5340;
struct Unit;
struct Damage_140369EF0;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int bMissile, D2DamageStrc* pDamage);   // 0x000000014034D310
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014034EBA0
int sub_0000000140369EF0(Unit* pUnit, Damage_140369EF0* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140369EF0
void D2GAME_RollPhysicalDamage(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x000000014036A060
// iblis: differs the same object under the type this unit uses

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    const unsigned int nRoll = SEED_RollRandomNumber(pSeed);
    if ((nMax - 1) & nMax)
        return nRoll % static_cast<unsigned int>(nMax);
    return nRoll & (nMax - 1);
}

inline int SEED_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), 100);
}

struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, Record_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object under the type this unit uses
struct MonsterRecord
{
    char unk0x00[0xC];
    int nExempt;                            // 0x0C
};
MonsterRecord* sub_000000014026DE80(unsigned char nVersion, int bExpansion, int nClassId);   // 0x000000014026DE80
// iblis: differs the same object under the type this unit uses
struct Record_1400670E0
{
    char unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStatList, nStat << 16, pRecord);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline bool MONSTERS_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return false;
    if (pData->nTypeFlags & nFlag)
        return true;
    return false;
}

inline int MONSTERS_IsHireling(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    MonsterRecord* pRecord = sub_000000014026DE80(pUnit->nItemsTxtVersion, pUnit->nItemsTxtVersion != 1, pUnit->dwClassId);
    if (pRecord)
        return pRecord->nExempt;
    return 0;
}

inline int MONSTERS_IsBoss(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return 0;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nItemsTxtVersion, pUnit->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & 0x40;
}

inline int SKILLS_CheckPsychicHammer(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
        return 0;
    if (UNITS_IsInTown(pUnit) || UNITS_IsInTown(pTarget))
        return 0;
    switch (pTarget->dwUnitType)
    {
    case 0:
    case 1:
        return 1;
    default:
        return 0;
    }
}

// The psychic hammer's hit (SKILLS_SrvDo022): damage to the unit in front, with a chance to knock it back that depends on what it is.
// 0x00000001403FC180
int sub_00000001403FC180(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (!SKILLS_CheckPsychicHammer(pGame, pUnit))
        return 0;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pGame, pUnit);
    D2DamageStrc tDamage = {};
    D2GAME_RollPhysicalDamage(pUnit, &tDamage, nSkillId, nSkillLevel);
    sub_0000000140369EF0(reinterpret_cast<Unit*>(pUnit), reinterpret_cast<Damage_140369EF0*>(&tDamage), nSkillId, nSkillLevel);
    SUNITDMG_ExecuteEvents(pGame, pUnit, pTarget, 1, &tDamage);
    tDamage.wResultFlags |= 1;
    int nChance = 0;
    const int nLevel1 = STATLIST_UnitGetStatValue(pTarget, 12);
    const int nLevel2 = STATLIST_UnitGetStatValue(pTarget, 12);
    // Both levels are the target's, so the difference is always nothing.
    int nLevel = nSkillLevel + (nLevel1 - nLevel2);
    nLevel = (nLevel > 1 ? nLevel : 1) < nSkillLevel ? (nLevel > 1 ? nLevel : 1) : nSkillLevel;
    if (UNITS_GetUnitType(pTarget) == 0 || MONSTERS_IsHireling(pTarget))
        nChance = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x190[3], nSkillId, nLevel);
    else if (MONSTERS_IsBoss(pTarget))
        nChance = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x190[2], nSkillId, nLevel);
    else if (MONSTERS_CheckTypeFlag(pTarget, 8))
        nChance = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x190[1], nSkillId, nLevel);
    else
        nChance = sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x190[0], nSkillId, nLevel);
    if (nChance > 0 && SEED_RollPercentage(pUnit) < nChance)
        tDamage.wResultFlags |= 8;
    if (!(STATLIST_UnitGetStatValue(pTarget, 6) >> 8))
        tDamage.wResultFlags |= 2;
    SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pTarget, &tDamage);
    return 1;
}
