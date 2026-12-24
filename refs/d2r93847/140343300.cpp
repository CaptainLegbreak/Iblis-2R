// 0x000000014054EB00  Source/D2Game/Quests/a5q5.cpp
// Adapted from Iblis-Codex ACT5Q5_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a5q5.cpp) and D2MOO (MIT): an
// Ancient falls: its statue is marked for respawn and hit by the death missile; when the last one falls the quest is
// done, the killer is rewarded (Rite of Passage) and the arreat summit portal object appears.
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
};

struct D2Act5Quest5Strc
{
    unsigned char bAncientsDefeated;                 // +0x00
    char _unk0x01[0x3];
    unsigned char bTimerActive;                      // +0x04
    char _unk0x05[0x7];
    int nActivePortalCount;                          // +0x0C
    unsigned char active;                            // +0x10
    unsigned char bActivatable;                      // +0x11
    char _unk0x12[0x2];
    int nAncientStatueGUID[3];                       // +0x14
    int nAncientMonsterGUID[3];                      // +0x20
    unsigned char bAncientMonsterSpawned[3];         // +0x2C
    char _unk0x2F[0x1];
    int nAncientStatueObjectMode[3];                 // +0x30
    unsigned char bAncienStatueRespawned[3];         // +0x3C
    char _unk0x3F[0x1];
    int nAncientsSpawned;                            // +0x40
    int nAncientsAlive;                              // +0x44
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef int(*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest5Strc tQuestDataEx;                   // +0x20
    char _unk0x68[0x2A0];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2MissileStrc
{
    unsigned int dwFlags;                            // +0x00
    D2UnitStrc* pOwner;                              // +0x08
    D2UnitStrc* pOrigin;                             // +0x10
    D2UnitStrc* pTarget;                             // +0x18
    int nMissile;                                    // +0x20
    int nX;                                          // +0x24
    int nY;                                          // +0x28
    int nTargetX;                                    // +0x2C
    int nTargetY;                                    // +0x30
    int nGfxArg;                                     // +0x34
    int nVelocity;                                   // +0x38
    int nSkill;                                      // +0x3C
    int nSkillLevel;                                 // +0x40
    unsigned char pad0044[0x24];
    int nCastId;                                     // +0x68
    unsigned char pad006C[0x2C];
};

void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
int sub_000000014054AFF0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x000000014054AFF0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2UnitStrc* sub_00000001405371A0(D2GameStrc*, D2MissileStrc*);   // 0x00000001405371A0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
void ACT5Q5_RewardPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140550C20
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT5Q5_UnitIterate_SetPrimaryGoalDoneForPartyMembers(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054F160
int sub_000000014054F0E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014054F0E0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs the sixth argument is the room the object is spawned in (UNITS_GetRoom of the killed Ancient), not a unit
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int ACT5Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140550920
int PATH_GetXPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath);   // 0x0000000140341A30

inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
#line 1738 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetPositionX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int UNITS_GetPositionY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

static __forceinline void ACT5Q5_SpawnStatueMissile(D2QuestArgStrc* pQuestArg, int nObjectId, D2QuestDataStrc* pQuestData)
{
    D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, nObjectId);
    if (!pObject)
    {
        return;
    }

    D2MissileStrc missileParams = {};
    missileParams.dwFlags = 0x420;
    missileParams.pOwner = pQuestArg->pTarget;
    missileParams.pOrigin = pQuestArg->pTarget;
    missileParams.nMissile = 541;
    missileParams.nTargetX = UNITS_GetPositionX(pObject);
    missileParams.nTargetY = UNITS_GetPositionY(pObject);
    missileParams.nSkillLevel = 1;
    missileParams.nCastId = -1;
    sub_00000001405371A0(pQuestData->pGame, &missileParams);
}

// 0x000000014054EB00
void ACT5Q5_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestDataEx->bActivatable || !pQuestDataEx->active || pQuestDataEx->nActivePortalCount)
    {
        return;
    }

    if (!pQuestDataEx->bTimerActive)
    {
        pQuestDataEx->bTimerActive = 1;
        QUESTS_CreateTimer(pQuestData, sub_000000014054AFF0, 2);
    }

    int nObjectId;
#line 736 "D2Game\\src\\Quests\\a5q5.cpp"
    switch (UNITS_GetUnitClassId(pQuestArg->pTarget, __FILE__, __LINE__))
    {
    case 540:
        pQuestDataEx->bAncienStatueRespawned[2] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[2];
        break;

    case 541:
        pQuestDataEx->bAncienStatueRespawned[0] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[0];
        break;

    case 542:
        pQuestDataEx->bAncienStatueRespawned[1] = 1;
        nObjectId = pQuestDataEx->nAncientStatueGUID[1];
        break;

    default:
        return;
    }

    ACT5Q5_SpawnStatueMissile(pQuestArg, nObjectId, pQuestData);
    QUESTS_TriggerFX(pQuestData->pGame, 18);

    --pQuestDataEx->nAncientsAlive;
    if (pQuestDataEx->nAncientsAlive)
    {
        return;
    }

    pQuestDataEx->bAncientsDefeated = 1;
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    if (pQuestArg->pPlayer)
    {
        D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer);
        if (!QUESTRECORD_GetQuestState(pQuestFlags, 39, 0) && STATLIST_GetUnitBaseStat(pQuestArg->pPlayer, 12, 0) >= 20 * (pQuestData->pGame->nDifficulty + 1))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 39, 0);
            QUESTRECORD_SetQuestState(pQuestFlags, 39, 13);
            ACT5Q5_RewardPlayer(pQuestArg->pGame, pQuestArg->pPlayer);
        }
    }

    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, ACT5Q5_UnitIterate_SetPrimaryGoalDoneForPartyMembers);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_000000014054F0E0);
    QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a5q5.cpp", 774);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pQuestArg->pTarget);
    D2GameStrc* pGame = pQuestArg->pGame;
    sub_0000000140490410(2, 561, UNITS_GetClientX(pQuestArg->pTarget), UNITS_GetClientY(pQuestArg->pTarget), pGame, pRoom, 1, 0, 0, nullptr);

    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, pQuestData->nSeqId);
    if (pQuest)
    {
        pQuest->pfSeqFilter(pQuest);
    }

    if (pQuestData->fLastState != 13)
    {
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 13, nullptr, ACT5Q5_UnitIterate_StatusCyclerEx, true);
    }
}
