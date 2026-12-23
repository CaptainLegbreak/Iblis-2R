#include "D2Assert.h"
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x008
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x011
    char unk0x12;                           // 0x012
    unsigned char nState;                   // 0x013
    char unk0x14[0x1C - 0x14];
    unsigned char nStatusFlags;             // 0x01C
    char unk0x1D[0x310 - 0x1D];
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
    char unk0x00[0x38];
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
    int mode;                               // 0x0C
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
    char unk0x00[0x8A];
    unsigned char nAIdel[3];                // 0x8A
    char unk0x8D[0x90 - 0x8D];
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
    char unk0x30[0x3C - 0x30];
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
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_000000014042C800(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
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
int sub_000000014042D620(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x000000014042D620
inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nHighSeed;
    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed);
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollSeed(&pUnit->pSeed) % 100;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_00000001404318D0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404318D0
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
inline void ACT4Q1_OnIzualActivated(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 22);
    if (!pQuestData || !pQuestData->bNotIntro || pQuestData->nState >= 2)
        return;
    pQuestData->nStatusFlags = 0;
    pQuestData->nState = 2;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<UnitCallback_140378CE0>(sub_00000001404318D0));
}

// AITHINK_Fn055_Izual: starts its quest, then swings at its target between novas, which it casts by chance in and out of melee.
// 0x00000001404A4860
void sub_00000001404A4860(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned int nTickDifficulty = pAiTickParam->nDifficulty;
    const unsigned int& nDifficulty = nTickDifficulty;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if (!pAiControl->dwAiParam[0])
    {
        pAiControl->dwAiParam[0] = 1;
        ACT4Q1_OnIzualActivated(pGame);
    }
    if (pAiControl->dwAiParam[1])
    {
        sub_000000014042C5B0(pGame, pUnit, pAiControl->dwAiParam[1]);
        pAiControl->dwAiParam[1] = 0;
        return;
    }
    if (!bCombat)
    {
        if (pMonStatsTxt->nSkill[0] >= 0 && nDistance < 10)
        {
            if (pAiControl->dwAiParam[2] > 0)
            {
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
                return;
            }
            if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[2][nDifficulty])
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
                pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[4][nDifficulty];
                pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[5][nDifficulty];
                return;
            }
        }
        if (pAiControl->dwAiParam[2] <= 0 && !((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty]))
        {
            if (nDistance > 10)
                sub_000000014042D620(pGame, pUnit, pTarget, 2, 6, 9);
            else
                sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAIdel[nDifficulty]);
            return;
        }
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    if (pAiControl->dwAiParam[2] <= 0 && !((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty]))
    {
        pAiControl->dwAiParam[2] = 0;
        if (pMonStatsTxt->nSkill[0] < 0 || !((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[3][nDifficulty]))
        {
            sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->nAIdel[nDifficulty]);
        }
        else
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, nX, nY);
                pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[4][nDifficulty];
                pAiControl->dwAiParam[2] = pMonStatsTxt->wAiParam[5][nDifficulty];
        }
        return;
    }
    if (pAiControl->dwAiParam[2] > 0)
        --pAiControl->dwAiParam[2];
    AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
}
