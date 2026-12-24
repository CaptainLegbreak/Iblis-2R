#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2UnitStrc;
struct D2SkillListStrc;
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
    char unk0x90[0x48];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0xE0[0x20];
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
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    int nSkillMode;                         // 0x10
    char _unk0x14[0x2C];
    int nSkillLevel;                        // 0x40
    char _unk0x3C[0x8];
    int nOwnerGUID;                         // 0x4C
    char _unk0x48[0x4];
    int bExcludeFromHighest;                // 0x54
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct Record_1401B7560
{
    char unk0x00[0x74];
    short wAuraStat[6];                     // 0x74
    char unk0x80[0xDE];
    short wProgOverlay;                     // 0x15E
    char unk0x160[0x30];
    int nCalc0x190;                         // 0x190
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1230];
    int nRecords_1268;             // 0x1230
    char unk0x126C[0x2C];
    int nItemStatCostTxtRecordCount;        // 0x1260
    char unk0x129C[0x27C];
    int* pLimit_1500;                       // 0x14E0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetItemsTxtVersion(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nItemsTxtVersion;
}

struct Object_1401B5340;
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0* pUnit, Entry_14024AAB0* pSkill, int nFlags);   // 0x000000014024B130
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += SKILLS_GetBonusSkillLevel(reinterpret_cast<Game_14024AAB0*>(pUnit), reinterpret_cast<Entry_14024AAB0*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
}

struct StatList;
struct StatRecord;
struct Damage_1403FCEA0
{
    char unk0x00[0x1C];
    int nField1C;                           // 0x1C
};
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00

inline int STATLIST_GetBaseStatValue(unsigned char nVersion, StatList* pStatList, int nStat, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, nStat << 16 | nLayer, pRecord);
}

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x000000014023A360
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset

inline D2UnitStrc* PATH_GetTargetUnit(D2DynamicPathStrc* pDynamicPath)
{
    if (!pDynamicPath)
        return nullptr;
    return pDynamicPath->pTargetUnit;
}

inline D2UnitStrc* SUNIT_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = PATH_GetTargetUnit(pUnit->pDynamicPath);
    return pTarget != pUnit ? pTarget : nullptr;
}

// Raises the strike by what a skill's state is worth for each point its first stat holds, and shows the skill's overlay on the
// target. The higher of the state's level and the unit's own level of the skill counts.
// 0x00000001403FCEA0
void sub_00000001403FCEA0(D2GameStrc* pGame, D2UnitStrc* pUnit, StatList* pStatList, Damage_1403FCEA0* pDamage)
{
    const int nSkillId = STATLIST_GetBaseStatValue(UNITS_GetItemsTxtVersion(pUnit), pStatList, 350, 0);
    const unsigned char nVersion = UNITS_GetItemsTxtVersion(pUnit);
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt)
        return;
    const int nStateLevel = STATLIST_GetBaseStatValue(UNITS_GetItemsTxtVersion(pUnit), pStatList, 351, 0);
    D2_ASSERT(pUnit);
    const int nUnitLevel = SKILLS_GetSkillLevel(pUnit, SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId), 1);
    const int nSkillLevel = nUnitLevel <= nStateLevel ? nStateLevel : nUnitLevel;
    if (nSkillLevel <= 0)
        return;
    const short nStat = pSkillsTxt->wAuraStat[0];
    if (nStat < 0 || nStat >= DATATBLS_GetDataTables(nVersion)->nItemStatCostTxtRecordCount)
        return;
    int nValue = STATLIST_GetBaseStatValue(nVersion, pStatList, nStat, 0);
    if (nValue <= 0)
        return;
    nValue *= sub_000000014028D240(pGame->nItemsTxtVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pSkillsTxt->nCalc0x190, nSkillId, nSkillLevel);
    pDamage->nField1C += nValue;
    D2UnitStrc* pTarget = SUNIT_GetTargetUnit(pUnit->pUnkD8, pUnit);
    if (!pTarget)
        return;
    const short nOverlay = pSkillsTxt->wProgOverlay;
    if (nOverlay > 0 && nOverlay < DATATBLS_GetDataTables(nVersion)->nRecords_1268)
        UNITS_SetOverlay(pTarget, nOverlay);
}
