#include "D2R/SkillLevel.h"
#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char unk0x1C[0x38 - 0x1C];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x10 - 0x08];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                                 // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x60 - 0x58];
    struct D2GameStrc* pGame;               // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonStats2Txt
{
    char unk0x00[0x0E];
    unsigned char nMeleeRng;                // 0x0E
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    D2MonStats2Txt* pMonstats2Txt;          // 0x30
    char unk0x38[0x3C - 0x38];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
struct D2DrlgLevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x1500 - 0xF9C];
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
struct D2SkillsTxtRecord
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtRecord* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    return nMonsterId >= nRecords ? -1 : nMonsterId;
}
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollUnitSeed(pUnit) % (unsigned int)nMax;
    return AI_RollUnitSeed(pUnit) & (nMax - 1);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollLimited(pUnit, 100);
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline int DUNGEON_IsTownLevelId(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    default:
        return 0;
    }
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    return DUNGEON_IsTownLevelId(pRoom->data->pLevel->nLevelId);
}
struct Record_1401B7560
{
    char unk0x00[0x190];
    int aCalcs[4];                          // 0x190
    char unk0x1A0[0x1C0 - 0x1A0];
    int nRange;                             // 0x1C0
    int nRangePerLevel;                     // 0x1C4
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
inline int SKILLS_EvaluateSkillFormula(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel)
{
    return sub_00000001402C1610(pGame->nVersion, reinterpret_cast<Object_1402019A0*>(pUnit), nCalc, nSkillId, nSkillLevel);
}
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the unit and its skill record under the type names this unit uses
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, int nSkillId)
{
    D2_ASSERT(pUnit);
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
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nVersion));
}

// AITHINK_AssasinSentryHasLostTarget: whether a sentry is done: without an owner outside town, or out of shots, it dies; a shot is counted when it fires.
// 0x0000000140488A30
int sub_0000000140488A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam, int bDecreaseParam)
{
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return 1;
    }
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOwner);
    if (!pRoom || DUNGEON_IsRoomInTown(pRoom))
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return 1;
    }
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (pAiControl->dwAiParam[1] < 0)
    {
        const int nSkillId = pAiTickParam->pMonstatsTxt->nSkill[0];
        Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nVersion, nSkillId);
        if (!pSkillsTxtRecord)
        {
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
            return 1;
        }
        D2SkillStrc* pSkill = SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId);
        if (!pSkill)
        {
            AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
            return 1;
        }
        const int nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
        D2AiControlStrc* pAiControlSet = pAiTickParam->pAiControl;
        pAiControlSet->dwAiParam[1] = SKILLS_EvaluateSkillFormula(pGame, pUnit, pSkillsTxtRecord->aCalcs[3], nSkillId, nSkillLevel);
    }
    if (pAiControl->dwAiParam[1] <= 0)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
        return 1;
    }
    if (bDecreaseParam)
        --pAiControl->dwAiParam[1];
    return 0;
}
