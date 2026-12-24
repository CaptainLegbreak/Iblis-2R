#include "D2Assert.h"
struct D2QuestDataStrc
{
    int id;                                 // 0x00
    char unk0x04[0x08 - 0x04];
    struct D2GameStrc* pGame;               // 0x08
    char unk0x10;                           // 0x10
    unsigned char bNotIntro;                // 0x11
    char unk0x12;                           // 0x12
    unsigned char nState;                   // 0x13
    unsigned char fLastState;               // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x20 - 0x1D];
    char aQuestDataEx[0x11];                // 0x20
    unsigned char exitHandled;              // 0x31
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
    char unk0x107[0x16C - 0x107];
    int nSkillUseCounter;                   // 0x16C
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
    char unk0x78[0xBF - 0x78];
    unsigned char nStepNum;                 // 0xBF
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
    struct D2SkillStrc* pCurrentSkill;      // 0x18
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
    int nSkillUse;                          // 0x12C
    char unk0x130[0x148 - 0x130];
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
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
int sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
// iblis: differs its result is tested here (test eax, eax after the call), so it returns an int
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
struct SkillsTxt_1404461A0
{
    char unk0x00[0xA0];
    short wAuraState;                       // 0xA0
    short nAuraTargetState;                 // 0xA2
    char unk0xA4[0x2EC - 0xA4];
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x11E8 - 0xF9C];
    struct SkillsTxt_1404461A0* pRecords_11E8;   // 0x11E8
    unsigned long long nSkillsTxt;          // 0x11F0
    char unk0x11F8[0x1500 - 0x11F8];
    int* pLimit_1500;                       // 0x1500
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
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x04 - 0x01];
    int nFrame;                             // 0x04
    char unk0x08[0x38 - 0x08];
    UnitEvent* pNext;                       // 0x38
};
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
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
    unsigned long long nSeed = pUnit->pSeed.nLowSeed;
    nSeed = nSeed * 0x6AC690C5ull + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
inline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollUnitSeed(pUnit) % 100;
}
inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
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
typedef int (*AiTargetFilter)(D2UnitStrc* pUnit, D2UnitStrc* pTarget);
D2UnitStrc* sub_000000014043A740(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int* pBestScore, int* pTargetCount, void* pArg6, AiTargetFilter pfFilter);   // 0x000000014043A740
int sub_0000000140384070(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140384070
int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
inline int ACT5Q5_IsNotActivatable(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
    return !pQuestData->exitHandled;
}
__forceinline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}
__forceinline void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    D2GAME_EVENTS_Delete(pGame, pUnit, 2);
    EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}
inline SkillsTxt_1404461A0* SKILLS_GetSkillsTxtRecord(unsigned char nVersion, int nSkillId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if ((unsigned long long)nSkillId < pDataTables->nSkillsTxt)
        return &pDataTables->pRecords_11E8[nSkillId];
    return nullptr;
}
int sub_00000001403D4F30(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent);   // 0x00000001403D4F30
unsigned int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
inline int STATES_CheckTargetState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    return sub_0000000140255660(pUnit, nState);
}
__forceinline int AITACTICS_TryChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    return sub_000000014038C4A0(pGame, &tModeChange, 1);
}
inline int AITACTICS_TryWalkToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    if (!nSteps)
        nSteps = 1;
    return sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}

// AITHINK_AncientBarb2SkillHandler: steps back from a melee by chance, shouts when neither shout is on, strikes what is near and walks to the rest.
// 0x00000001404461A0
void sub_00000001404461A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nTickDifficulty = pAiTickParam->nDifficulty;
    const unsigned char& nDifficulty = nTickDifficulty;
    D2_ASSERT(pUnit);
    D2SeedStrc* pSeed = &pUnit->pSeed;
    if (ACT5Q5_IsNotActivatable(pGame))
    {
        sub_00000001403D47E0(pGame, pUnit, 25);
        return;
    }
    int nScore;
    int nCount;
    D2UnitStrc* pTarget = sub_000000014043A740(pGame, pUnit, (D2AiControlStrc*)pAiTickParam, &nScore, &nCount, nullptr, sub_0000000140384070);
    if (!pTarget)
        pTarget = pAiTickParam->pTarget;
    if (!pTarget)
    {
        sub_00000001403D47E0(pGame, pUnit, 25);
        return;
    }
    const int bInMeleeRange = sub_000000014023C6E0(pUnit, pTarget, 0, nullptr);
    const int nDistance = UNITS_GetDistanceToOtherUnit(pUnit, pTarget);
    if (bInMeleeRange && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[3][nDifficulty])
    {
        if (sub_00000001403D4F30(pGame, pUnit, pTarget, (unsigned char)pMonStatsTxt->wAiParam[4][nDifficulty], 1))
        {
            AITACTICS_Idle(pGame, pUnit, 25);
            return;
        }
    }
    const int nSkillId = pMonStatsTxt->nSkill[0];
    if (nSkillId > 0)
    {
        SkillsTxt_1404461A0* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nVersion, nSkillId);
        if (pSkillsTxt)
        {
            const int bShouted = (pSkillsTxt->wAuraState > 0 && pSkillsTxt->wAuraState <= DATATBLS_GetDataTables(pGame->nVersion)->nStates && sub_0000000140255660(pUnit, pSkillsTxt->wAuraState)) || (pSkillsTxt->nAuraTargetState > 0 && pSkillsTxt->nAuraTargetState <= DATATBLS_GetDataTables(pGame->nVersion)->nStates && STATES_CheckTargetState(pTarget, pSkillsTxt->nAuraTargetState));
            if (!bShouted && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[2][nDifficulty] && UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkillMode[0], nSkillId, nullptr, 0, 0, 0))
                return;
        }
    }
    if (nDistance < pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty] && AITACTICS_TryChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget))
            return;
    }
    if (nDistance >= pMonStatsTxt->wAiParam[0][nDifficulty] && AITACTICS_TryWalkToTargetUnitWithSteps(pGame, pUnit, pTarget, (unsigned char)(nDistance - pMonStatsTxt->wAiParam[0][nDifficulty])))
        return;
    sub_00000001403D47E0(pGame, pUnit, 10);
}
