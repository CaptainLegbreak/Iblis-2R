#include "D2Assert.h"
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x8 - 0x4];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10;                           // 0x10
    unsigned char bNotIntro;                // 0x11
    char unk0x12;                           // 0x12
    unsigned char nState;                   // 0x13
    unsigned char fLastState;               // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x31 - 0x1D];
    unsigned char bStatusIterated;          // 0x31
    char unk0x32[0x270 - 0x32];
    void* pCallback[4];                     // 0x270
    char unk0x290[0x310 - 0x290];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
    char unk0x174[0x21D8 - 0x174];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char unk0x1C[0x2A - 0x1C];
    short nBaseClassId;                     // 0x2A
    char unk0x2C[0x30 - 0x2C];
    D2AiControlStrc* pAiControl;            // 0x30
    struct D2PathInfoStrc* pPathInfo;         // 0x38
    char unk0x48[0x68 - 0x40];
    int nState;                             // 0x68
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x10 - 0x8];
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
    char unk0x90[0xF0 - 0x90];
    int nLastAttackerType;                                // 0xF0
    int nLastAttackerId;                                // 0xF4
    char unk0xF8[0x100 - 0xF8];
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
    char unk0x04[0x44 - 0x4];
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
    char unk0x08[0x10 - 0x8];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    D2MonStats2Txt* pMonstats2Txt;          // 0x30
    unsigned char nDifficulty;              // 0x38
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
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill_Inline(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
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
void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;
    if (pMonsterData)
        return pMonsterData->pPathInfo;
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
    unsigned long long nSeed = pSeed->nLowSeed;
    nSeed = nSeed * 0x6AC690C5ull + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
// Walks to the target along one of two kinds of path.
inline int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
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
    char unk0x10[0x18 - 0x10];
    int nDistance;                          // 0x18
    int nSecondDistance;                    // 0x1C
    int nMaxDistance;                       // 0x20
    char unk0x24[0x28 - 0x24];
    int nMaxSecondDistance;                 // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nLifePercent;                       // 0x30
    int nCount;                             // 0x34
    int nLife;                              // 0x38
    char unk0x3C[0x68 - 0x3C];
};
typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
__forceinline int AIUTIL_CheckIfMonsterUsesSkill(D2UnitStrc* pUnit, short nSkillId)
{
    if (pUnit->dwUnitType != 1)
        return 0;
    D2MonStatsTxt* pMonStatsTxt = (D2MonStatsTxt*)sub_00000001400670E0(pUnit->nVersion, pUnit->dwClassId);
    if (!pMonStatsTxt)
        return 0;
    for (int i = 0; i < 8; ++i)
    {
        if (pMonStatsTxt->nSkill[i] == nSkillId)
            return 1;
    }
    return 0;
}
int sub_000000014033AB60(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014033AB60
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_000000014032E420(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, bool bCheckHostile);   // 0x000000014032E420
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
int sub_00000001403D4F30(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x00000001403D4F30
int sub_0000000140462260(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pArgs);   // 0x0000000140462260
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}
inline int MONSTERUNIQUE_GetBossHcIdx(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return -1;
    return pUnit->pMonsterData->nBaseClassId;
}
inline void ACT5Q1_OnSiegeBossActivated(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 31);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->nState >= 2 || MONSTERUNIQUE_GetBossHcIdx(pUnit) != 42)
        return;
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = 2;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014033AB60);
}
inline D2UnitStrc* SUNIT_GetLastAttacker(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!(pUnit->secondaryFlags & 0x20000))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nLastAttackerType, pUnit->nLastAttackerId);
}
__forceinline D2UnitStrc* AITACTICS_GetTargetMinion(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = SUNIT_GetLastAttacker(pGame, pUnit);
    if (!pTarget)
        return nullptr;
    switch (pTarget->dwUnitType)
    {
    case 0:
        if (pTarget->mode == 0 || pTarget->mode == 17)
            return nullptr;
        return pTarget;
    case 1:
        if (pTarget->mode == 0 || pTarget->mode == 12)
            return nullptr;
        return sub_000000014032E420(pGame, pUnit, pTarget, true) ? pTarget : nullptr;
    default:
        return nullptr;
    }
}

// AITHINK_Fn120_Overseer: rallies its band when struck, strikes in combat, heals or whips its minions, and keeps its distance while it has any.
// 0x00000001404624E0
void sub_00000001404624E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    const unsigned int nDifficulty = (unsigned int)(unsigned long long)pAiTickParam->nDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    ACT5Q1_OnSiegeBossActivated(pGame, pUnit);
    D2UnitStrc* pMinion = AITACTICS_GetTargetMinion(pGame, pUnit);
    if (pMonStatsTxt->nSkill[0] >= 0 && AIUTIL_IsGettingHit(pUnit) && pGame->frame > pAiControl->dwAiParam[0] && pMinion && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[0]))
    {
        AITACTICS_UseSkill_Inline(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pMinion, 0, 0);
        pAiControl->dwAiParam[0] = pGame->frame + pMonStatsTxt->wAiParam[0][nDifficulty];
        return;
    }
    if (bCombat && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[5][nDifficulty])
    {
        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[6][nDifficulty])
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 5, pTarget);
        else
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.pSecond = nullptr;
    tArgs.nMaxDistance = 576;
    tArgs.nCount = 0;
    tArgs.nMaxSecondDistance = 400;
    tArgs.nLifePercent = 50;
    sub_00000001403BC5D0(pGame, pUnit, &tArgs, (void*)sub_0000000140462260, 1);
    D2UnitStrc* pHealTarget = tArgs.pResult;
    D2UnitStrc* pDistantTarget = tArgs.pSecond;
    const int nMinions = tArgs.nCount;
    if (pMonStatsTxt->nSkill[1] >= 0 && pHealTarget && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty] && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[1]))
    {
        AITACTICS_UseSkill_Inline(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pHealTarget, 0, 0);
        return;
    }
    if (pMonStatsTxt->nSkill[2] && pDistantTarget && AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[2][nDifficulty] && STATLIST_GetUnitAlignment(pUnit) != 2 && AIUTIL_CheckIfMonsterUsesSkill(pUnit, pMonStatsTxt->nSkill[2]))
    {
        AITACTICS_UseSkill_Inline(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pDistantTarget, 0, 0);
        return;
    }
    if (nMinions)
    {
        if (nDistance < pMonStatsTxt->wAiParam[3][nDifficulty] - pMonStatsTxt->wAiParam[4][nDifficulty])
        {
            sub_00000001403D4F30(pGame, pUnit, pTarget, (unsigned char)pMonStatsTxt->wAiParam[3][nDifficulty] - nDistance, 0);
            return;
        }
        if (nDistance > pMonStatsTxt->wAiParam[4][nDifficulty] + pMonStatsTxt->wAiParam[3][nDifficulty])
        {
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
            return;
        }
        if (AI_RollPercentage(pUnit) < 50)
        {
            AITACTICS_WalkToTargetWithRandomPathType(pGame, pUnit, pTarget, 5, 0);
            return;
        }
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    if (AI_RollPercentage(pUnit) < 60)
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    sub_00000001403D47E0(pGame, pUnit, 10);
}
