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
    char unk0x1D[0x21 - 0x1D];
    unsigned char b21;                   // 0x21
    char unk0x22[0x310 - 0x22];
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
    char unk0x90[0xB2 - 0x90];
    unsigned short nSoundId;                  // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                     // 0xB8
    char unk0xC0[0x100 - 0xC0];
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
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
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
int sub_000000014042CC10(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x000000014042CC10
int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x000000014042CEE0
D2UnitStrc* sub_0000000140415470(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x0000000140415470
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x00000001403772D0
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
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    return (unsigned int)nSeed;
}
__forceinline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollUnitSeed(pUnit) % (unsigned int)nMax;
    return AI_RollUnitSeed(pUnit) & (nMax - 1);
}
__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return AI_RollLimited(pUnit, 100);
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
    return sub_000000014042CC10(pGame, pUnit, nX, nY, nMaxDistance, 0, nFlags);
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return AI_RollSeed(pSeed) % (unsigned int)nMax;
    return AI_RollSeed(pSeed) & (nMax - 1);
}
struct StatList;
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = (StatList*)pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, pRecord);
}
typedef int (*UnitCallback_140378CE0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_140378CE0 pfnCallback);   // 0x0000000140378CE0
int sub_000000014040F770(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x000000014040F770
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
int sub_000000014040F7F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pData);   // 0x000000014040F7F0
// iblis: differs the iterator hands every callback a third argument, which this one leaves unused
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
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
inline D2UnitStrc* AIGENERAL_GetMinionOwner(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_00000001403772D0(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}
inline D2UnitStrc* SUNIT_GetPlayerFor(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (pUnit->dwUnitType == 0)
        return pUnit;
    D2UnitStrc* pOwner = AIGENERAL_GetMinionOwner(pUnit);
    if (!pOwner || pOwner->dwUnitType != 0)
        return nullptr;
    return pOwner;
}
inline void ACT2Q5_OnSummonerActivated(D2GameStrc* pGame, D2UnitStrc* pTarget)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 12);
    if (!pQuestData || pQuestData->bNotIntro != 1)
        return;
    if (!pQuestData->b21)
        pQuestData->b21 = 1;
    if (!pQuestData->fLastState)
        QUESTS_StateDebug(pQuestData, 1);
    if (pQuestData->nState >= 2)
        return;
    pQuestData->nStatusFlags = 0;
    D2GameStrc* pQuestGame = pQuestData->pGame;
    pQuestData->nState = 2;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040F770);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_000000014040F7F0);
    D2UnitStrc* pPlayer = SUNIT_GetPlayerFor(pTarget);
    if (pPlayer && pPlayer->dwClassId == 7)
    {
        pPlayer->nSoundId = 0x41;
        pPlayer->pSoundSync = pPlayer;
        sub_00000001402AA2B0(pPlayer);
        pPlayer->dwFlags |= 0x400;
    }
}

// AITHINK_Fn053_Summoner: starts its quest, backs off from a near target, and casts at whichever of fire and cold the target resists less.
// 0x00000001404A41A0
void sub_00000001404A41A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2_ASSERT(pUnit);
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const unsigned int nTickDifficulty = pAiTickParam->nDifficulty;
    const unsigned int& nDifficulty = nTickDifficulty;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    if (!pAiControl->dwAiParam[0])
    {
        ACT2Q5_OnSummonerActivated(pGame, pTarget);
        pAiControl->dwAiParam[0] = 1;
    }
    if (nDistance < 5 && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[5][nDifficulty])
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 6, 0);
    const int nFire = STATLIST_UnitGetStatValue(pTarget, 39, 0);
    const int nCold = STATLIST_UnitGetStatValue(pTarget, 43, 0);
    int bUseCold = nFire >= nCold;
    const int nX = CLIENTS_GetUnitX(pTarget);
    const int nY = CLIENTS_GetUnitY(pTarget);
    if ((int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[0][nDifficulty])
    {
        if (pMonStatsTxt->nSkill[4] >= 0 && (int)(AI_RollSeed(pSeed) % 100) < pMonStatsTxt->wAiParam[1][nDifficulty])
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[4], pMonStatsTxt->nSkill[4], pTarget, nX, nY);
            return;
        }
        int nSeenDistance;
        D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nSeenDistance, nullptr);
        if ((int)(AI_RollSeed(pSeed) % 100) > pMonStatsTxt->wAiParam[2][nDifficulty])
            bUseCold = !bUseCold;
        if (bUseCold)
        {
            if (pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < pMonStatsTxt->wAiParam[6][nDifficulty])
            {
                pAiControl->dwAiParam[1] = pGame->frame + pMonStatsTxt->wAiParam[3][nDifficulty];
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, nX, nY);
                return;
            }
            if (pMonStatsTxt->nSkill[0] >= 0 && pSeen && nDistance < pMonStatsTxt->wAiParam[7][nDifficulty])
            {
                AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pSeen, nX, nY);
                return;
            }
        }
        if (pMonStatsTxt->nSkill[3] >= 0 && pGame->frame > pAiControl->dwAiParam[2])
        {
            pAiControl->dwAiParam[2] = pGame->frame + pMonStatsTxt->wAiParam[4][nDifficulty];
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[3], pMonStatsTxt->nSkill[3], pTarget, nX, nY);
            return;
        }
        if (pMonStatsTxt->nSkill[2] >= 0 && pSeen && nDistance < pMonStatsTxt->wAiParam[7][nDifficulty])
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[2], pMonStatsTxt->nSkill[2], pSeen, nX, nY);
            return;
        }
        if (!bUseCold && pMonStatsTxt->nSkill[1] >= 0 && pGame->frame > pAiControl->dwAiParam[1] && nDistance < pMonStatsTxt->wAiParam[6][nDifficulty])
        {
            pAiControl->dwAiParam[1] = pGame->frame + pMonStatsTxt->wAiParam[3][nDifficulty];
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, nX, nY);
            return;
        }
        if (pMonStatsTxt->nSkill[4] >= 0)
        {
            AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[4], pMonStatsTxt->nSkill[4], pTarget, nX, nY);
            return;
        }
    }
    AITACTICS_WalkCloseToUnit(pGame, pUnit, 4);
}
