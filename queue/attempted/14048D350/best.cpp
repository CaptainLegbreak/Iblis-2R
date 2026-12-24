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
struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    unsigned char nSkillMode;                    // 0x10
    char _unk0x14[0x24];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4];
    int bExcludeFromHighest;                // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2MonStatsTxt
{
    char unk0x000[0x90];
    short nAiParam1[3];                     // 0x090
    short nAiParam2[3];                     // 0x096
    short nAiParam3[3];                     // 0x09C
    short nAiParam4[3];                     // 0x0A2
    short nAiParam5[3];                     // 0x0A8
    char unk0x0AE[0x116];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0xE];
    unsigned char nSkill1Mode;                 // 0x1D4
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;                 // 0x28
    char unk0x30[0xC];
    unsigned char nDifficulty;              // 0x3C
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char unk0x2D4[0x122C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    { ; while (pSkill) { 
        const auto local_687 = pSkill->pSkillsTxt->nSkillId;
if (local_687 == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
     pSkill = pSkill->pNextSkill; } }
    return pHighestLevelSkill;
}

// noalias: the image keeps what this wrote to the caller's locals in registers across the later calls
__declspec(noalias) D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
int UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkill, D2UnitStrc* pTarget, int nX, int y, unsigned char bFlag);   // 0x000000014042C430
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x000000014042C5B0
int sub_0000000140488A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int bCountDown);   // 0x0000000140488A30

struct Record_1401B7560
{
    char unk0x00[0x84];
    int auraRange;                          // 0x84
    char unk0x88[0x108];
    int aCalcs[2];                          // 0x190
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bFlag, short nPathType);   // 0x000000014042C800
// iblis: differs the image moves the third argument as a 64-bit pointer here; the units that declare it int pass a constant 0
int sub_000000014042CD00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x000000014042CD00
int sub_00000001404B0570(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nMode, int nArg5, int nArg6, unsigned char nArg7);   // 0x00000001404B0570
int sub_00000001404B10C0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2UnitStrc* pOwner, int bCombat, int nUnused, int nArg7, int nArg8);   // 0x00000001404B10C0
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
D2UnitStrc* sub_0000000140466400(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nRange);   // 0x0000000140466400
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
struct Unit;
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210
int MaxMana(Unit* pUnit);   // 0x0000000140256270
struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
D2UnitStrc* sub_00000001403B6460(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nUnused, int nSkillLevel);   // 0x00000001403B6460

__forceinline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    if (pSkill)
    {
        int nLevel = pSkill->nSkillLevel;
        if (pSkill->nOwnerGUID == -1)
            nLevel += sub_0000000140292180(pUnit, pSkill, 0);
        return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
    }
    return 0;
}


inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(&pUnit->pSeed) % 100;
}


inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline bool SUNIT_IsAlive(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    const auto local_115 = pUnit->dwFlagEx;
if (local_115 & 0x10000)
        return false;
    switch (pUnit->dwUnitType != 0)
    {
    case 0:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17)
            return false;
        return true;
    case 1:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12)
            return false;
        return true;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return false;
        return true;
    }
}

inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

inline int SKILLS_Calc(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nItemsTxtVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}

inline int D2_Max(int a, int b)
{
    return a > b ? a : b;
}

inline int D2_Min(int a, int b)
{
    return a < b ? a : b;
}

// A minion that keeps near its owner and looks after them: it uses its skill on what it finds when the owner's life or mana isn't full.
// 0x000000014048D350
void sub_000000014048D350(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
        return;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2UnitStrc* pFound = nullptr;
    int bInReach = 0;
    int nDistance = 0;
    int bCombat = pAiTickParam->bCombat;
    if (UNITS_GetDistanceToOtherUnit(pUnit, pOwner) >= pMonStatsTxt->nAiParam5[nDifficulty] && sub_00000001404B0570(pGame, pOwner, pUnit, 3, 0, 0, 6))
        return;
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, pMonStatsTxt->nSkill1);
    if (pTarget && !SUNIT_IsAlive(pTarget))
    {
        pTarget = nullptr;
        bCombat = 0;
    }
    const short nSkillId = pMonStatsTxt->nSkill1;
    D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId);
    if (nSkillId > 0 && pSkillsTxt && pSkill)
    {
        const int nRange = SKILLS_Calc(pGame, pUnit, pSkillsTxt->auraRange, pMonStatsTxt->nSkill1, SKILLS_GetSkillLevel(pUnit, pSkill));
        // the callee never reads its third argument and the image doesn't set it: what was passed isn't known
        pFound = sub_0000000140466400(pGame, pUnit, nullptr, D2_Min(D2_Max(nRange, 5), 50));
        if (pFound)
            nDistance = UNITS_GetDistanceToOtherUnit(pUnit, pFound);
    }
    if (nDistance >= pMonStatsTxt->nAiParam2[nDifficulty])
        pFound = nullptr;
    else if (pFound)
        bInReach = sub_0000000140283680(pUnit, pFound, 0, nullptr);
    // the value of the sixth argument isn't known: the callee never reads it
    if (sub_00000001404B10C0(pGame, pUnit, pFound, pOwner, bInReach, 0, 0, 6))
        return;
    int bNeeded = 0;
    if (SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[0], pMonStatsTxt->nSkill1, SKILLS_GetSkillLevel(pUnit, pSkill)))
    {
        const int nLife = STATLIST_UnitGetStatValue(pOwner, 6, 0);
        if (nLife < STATLIST_GetMaxLifeFromUnit(pOwner))
            bNeeded = 1;
    }
    if (SKILLS_Calc(pGame, pUnit, pSkillsTxt->aCalcs[1], pMonStatsTxt->nSkill1, SKILLS_GetSkillLevel(pUnit, pSkill)))
    {
        const int nMana = STATLIST_UnitGetStatValue(pOwner, 8, 0);
        if (nMana < MaxMana(reinterpret_cast<Unit*>(pOwner)))
            bNeeded = 1;
    }
    if (pFound && bInReach && bNeeded && pAiControl->dwAiParam[1] + pMonStatsTxt->nAiParam1[nDifficulty] < pGame->dwGameFrame)
    {
        UseSkill(pGame, pUnit, 8, pMonStatsTxt->nSkill1, pFound, 0, 0, 0);
        pAiControl->dwAiParam[1] = pGame->dwGameFrame;
    }
    else if (bCombat && pTarget && AI_RollPercentage(pUnit) < 25)
    {
        sub_000000014042CD00(pGame, pUnit, pTarget, pMonStatsTxt->nAiParam4[nDifficulty], 0);
    }
    else if (pFound)
    {
        sub_000000014042C800(pGame, pUnit, pFound, 2, 0, 0, 1, 7);
    }
    else
    {
        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAiParam3[nDifficulty]);
    }
}
