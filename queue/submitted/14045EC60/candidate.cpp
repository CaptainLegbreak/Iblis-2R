#include "D2Assert.h"
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x69];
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
    char unk0x1C[0x14];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x28];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x8];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x5C];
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
    char unk0x18[0x10];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x8];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x48];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x1C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x6D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x70];
    short wMissiles[8];                     // 0x70
    char unk0x80[0x10];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x104];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x40];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
    char unk0x58[0x8];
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
    char unk0x08[0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x8];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    D2MonStats2Txt* pMonstats2Txt;          // 0x30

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
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    AITACTICS_UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x8];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
__forceinline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
__forceinline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
int sub_00000001403D4E40(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110
void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
struct D2DifficultyLevelsTxt
{
    char unk0x00[0x0C];
    int nMonsterSkillBonus;                 // 0x0C
    char unk0x10[0x74];
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
    char unk0x29C[0xF60 - 0x29C];
    int nMonStatsTxtRecordCount;            // 0xF60
    char unk0xF64[0x14E0 - 0xF64];
    int* pLimit_1500;                       // 0x14E0
    char unk0x14E8[0x10];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x14F8
    int nDifficultyLevelsTxtRecordCount;    // 0x1500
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
inline void AITACTICS_WalkToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}
inline void AITACTICS_RunToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 1, nFlags);
}
inline void AITACTICS_RunToTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
}
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, int nMonsterId)
{
    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    return nMonsterId >= nRecords ? -1 : nMonsterId;
}
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (pUnit->pMonsterData)
        return pUnit->pMonsterData->pPathInfo;
    return nullptr;
}
// How the monster moves next: its path type, speed and distance; 0 leaves one as it is.
inline void MONSTERMODE_SetVelocityParams(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nMaxDistance)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
    {
        if (nMaxDistance >= 78)
            nMaxDistance = 77;
        pPathInfo->nMaxDistance = nMaxDistance;
    }
}
inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    MONSTERMODE_SetVelocityParams(MONSTERS_GetPathInfo(pUnit), nParam, nValue, nArg);
}
__forceinline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    unsigned long long nSeed = pUnit->pSeed.nHighSeed + 0x6AC690C5ull * pUnit->pSeed.nLowSeed;
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollUnitSeed(pUnit) % 100;
}
// Walks to the target along one of two kinds of path.
__forceinline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
// Walks away from the target, at most so many steps.
__forceinline int AITACTICS_WalkAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_00000001403D4E40(pGame, pUnit, nX, nY, nMaxDistance, 0, nFlags);
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    D2UnitStrc* pSecond;                    // 0x08
    char unk0x10[0x8];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0xC];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x2C];
};
struct Record_1400C5F30
{
    char unk0x00[0xBC];
    int dwRangeCalc;                         // 0xBC
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
int MISSILE_EvaluateMissileFormula(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, unsigned int nCalc, int nMissileId, int nLevel);   // 0x000000014028D750
inline D2DifficultyLevelsTxt* DATATBLS_GetDifficultyLevelsTxtRecord(unsigned char nVersion, unsigned char nDifficulty)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    int nIndex = !nDifficulty ? 0 : nDifficulty;
    if (nIndex >= pDataTables->nDifficultyLevelsTxtRecordCount - 1)
        nIndex = pDataTables->nDifficultyLevelsTxtRecordCount - 1;
    return &pDataTables->pDifficultyLevelsTxt[nIndex];
}
inline int MISSILE_GetRangeForMonster(unsigned char nVersion, unsigned char nDifficulty, D2UnitStrc* pUnit, Record_1400C5F30* pRecord, D2MonStatsTxt* pMonStatsTxt)
{
    D2DifficultyLevelsTxt* pLevels = DATATBLS_GetDifficultyLevelsTxtRecord(nVersion, nDifficulty);
    int nLevel = pLevels ? pLevels->nMonsterSkillBonus : 0;
    ++nLevel;
    return MISSILE_EvaluateMissileFormula(nVersion, nullptr, pUnit, pRecord->dwRangeCalc, pMonStatsTxt->wMissiles[2], nLevel);
}
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
extern const D2CoordStrc g_aHighPriestSkillOffsets[4];   // 0x0000000141647770
struct D2AiFindArgsStrc;
void sub_000000014045EB60();   // 0x000000014045EB60
// iblis: differs only its address is taken here

// AITHINK_Fn085_HighPriest: in turns strikes, heals its own, rains blows on its target from afar, shoots and moves about.
// 0x000000014045EC60
void sub_000000014045EC60(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    if (!pAiControl->dwAiParam[0])
    {
        if (bCombat)
        {
            if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[0][nDifficulty])
            {
                pAiControl->dwAiParam[0] = 1;
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
                return;
            }
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 1);
            return;
        }
        if (pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])
        {
            D2AiFindArgsStrc tArgs;
            tArgs.pResult = nullptr;
            tArgs.nMaxDistance = 2500;
            tArgs.nLife = 75;
            sub_00000001403BC5D0(pGame, pUnit, &tArgs, (void*)sub_000000014045EB60, 1);
            if (tArgs.pResult)
            {
                pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[2][nDifficulty] + pGame->frame;
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], tArgs.pResult, 0, 0);
                return;
            }
        }
        if (pMonStatsTxt->nSkill[0] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < pMonStatsTxt->wAiParam[7][nDifficulty] && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[3][nDifficulty])
        {
            const int nIndex = AI_RollUnitSeed(pUnit) & 3;
            const int nX = CLIENTS_GetUnitX(pTarget) + g_aHighPriestSkillOffsets[nIndex].nX;
            const int nY = CLIENTS_GetUnitY(pTarget) + g_aHighPriestSkillOffsets[nIndex].nY;
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
            pAiControl->dwAiParam[1] = pGame->frame + 100;
            return;
        }
        if (pMonStatsTxt->wAiParam[4][nDifficulty] > 0 && pMonStatsTxt->wMissiles[2] > 0)
        {
            Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nVersion, pMonStatsTxt->wMissiles[2]);
            if (pMissilesTxtRecord && nDistance < MISSILE_GetRangeForMonster(pGame->nVersion, nDifficulty, pUnit, pMissilesTxtRecord, pMonStatsTxt) - 2 && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[4][nDifficulty])
            {
                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
                return;
            }
        }
        if (AI_RollPercentage(pUnit) < 80)
        {
            if (nDistance > pMonStatsTxt->wAiParam[7][nDifficulty])
            {
                AITACTICS_WalkToTargetUnitWithSteps(pGame, pUnit, pTarget, 6);
                return;
            }
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 3, 0);
            return;
        }
    }
    pAiControl->dwAiParam[0] = 1;
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[6][nDifficulty])
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
            return;
        }
        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[5][nDifficulty])
        {
            AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 1);
            pAiControl->dwAiParam[0] = 0;
            return;
        }
        if (AI_RollPercentage(pUnit) < 90)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    if (nDistance < 6 && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[6][nDifficulty])
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 8, pTarget);
        return;
    }
    if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[5][nDifficulty])
    {
        pAiControl->dwAiParam[0] = 0;
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    if (AI_RollPercentage(pUnit) < 70)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 12);
}
